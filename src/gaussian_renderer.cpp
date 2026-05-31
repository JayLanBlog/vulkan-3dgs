#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include <thread>
#include <atomic>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// ── Scalar SH evaluation ──
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}

// ── 16-bit counting sort (1-pass, O(n+64K)) ──
static uint32_t countingSort16(std::vector<uint16_t>& keys,std::vector<uint32_t>& idx,std::vector<uint32_t>& buf,uint32_t n){
    if(n==0)return 0;
    static constexpr uint32_t B=65536;
    // Count
    uint32_t cnt[B]={};
    for(uint32_t i=0;i<n;i++)cnt[keys[i]]++;
    // Prefix sum
    uint32_t t=0;
    for(uint32_t b=0;b<B;b++){uint32_t c=cnt[b];cnt[b]=t;t+=c;}
    // Scatter (reverse order: larger key=closer → higher bucket)
    for(uint32_t i=0;i<n;i++){uint32_t b=keys[i],p=cnt[b]++;buf[p]=idx[i];}
    return n;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    mQuit.store(true,std::memory_order_release);mFrameCounter.fetch_add(1,std::memory_order_release);
    for(auto& t:mPool)if(t.joinable())t.join();
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    delete[] mWorkerDone; mWorkerDone=nullptr;
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)1000000);mRaw=raw;
    auto d=mCtx.getDevice();

    // ── Stop old pool ──
    mQuit.store(true,std::memory_order_release);
    mFrameCounter.fetch_add(1,std::memory_order_release);
    for(auto& t:mPool)if(t.joinable())t.join();
    mPool.clear();
    delete[] mWorkerDone; mWorkerDone=nullptr;
    mQuit.store(false,std::memory_order_release);
    mFrameCounter.store(0,std::memory_order_release);

    // ── Precompute cov3D ──
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // ── Buffers ──
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // ── Update descriptor set with new UBO ──
    if(mDS!=VK_NULL_HANDLE){
        VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};
        VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;
        w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;
        vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    }

    // ── Scratch ──
    mGp.resize(mN);mCompactVtx.resize(mN);
    mKeys.resize(mN);mKi.resize(mN);mSortBuf.resize(mN);

    // ── Thread pool ──
    mNumThreads=(int)std::thread::hardware_concurrency();
    if(mNumThreads<1)mNumThreads=4;if(mNumThreads>16)mNumThreads=16;
    mWorkerDone=new std::atomic<int>[mNumThreads];
    for(int i=0;i<mNumThreads;i++)mWorkerDone[i].store(-1,std::memory_order_release);

    for(int t=0;t<mNumThreads;t++){
        mPool.emplace_back([this,t](){
            while(true){
                int fc=mFrameCounter.load(std::memory_order_acquire);
                std::atomic<int>& myDone=mWorkerDone[t];
                int curDone=myDone.load(std::memory_order_acquire);
                while(curDone>=fc&&!mQuit.load(std::memory_order_acquire)){
                    std::this_thread::yield();
                    fc=mFrameCounter.load(std::memory_order_acquire);
                }
                if(mQuit.load(std::memory_order_acquire))return;
                // Process my chunk
                int chunk=((int)mN+mNumThreads-1)/mNumThreads;
                int s=t*chunk,e=std::min((int)mN,s+chunk);
                const float* vm=mFVM;const float* cam=mFCam;
                float fx=mFFx,fy=mFFy,tx=mFTx,ty=mFTy;
                glm::mat4 VP=mFVP;
                for(int i=s;i<e;i++){
                    auto& r=mRaw[(size_t)i];
                    float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
                    float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
                    float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
                    float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
                    if(dw<0.2f){mGp[(size_t)i].sigma=0.f;mKeys[(size_t)i]=0;continue;}
                    float ndcX=cv/dw,ndcY=ct/dw;
                    if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;mKeys[(size_t)i]=0;continue;}
                    
                    // Debug output for first few alive gaussians
                    static std::atomic<int> dbgCnt{0};
                    int dbgIdx = dbgCnt.fetch_add(1, std::memory_order_relaxed);
                    if(dbgIdx < 3) {
                        std::printf("[C++ DBG %d] i=%d pos=(%.6f,%.6f,%.6f) dw=%.6f ndc=(%.6f,%.6f)\n", 
                                    dbgIdx, i, px, py, pz, dw, ndcX, ndcY);
                    }
                    
                    float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
                    float inv=1.f/sqrtf(dx*dx+dy*dy+dz*dz);dx*=inv;dy*=inv;dz*=inv;
                    float cr,cg,cb;evalSH(dx,dy,dz,r.sh_dc,r.sh_rest,cr,cg,cb);
                    float alpha=1.f/(1.f+expf(-r.opacity));
                    // Match CUDA transformPoint4x3: t = V^T * [px,py,pz,1] (column-major view matrix)
                    float vx=vm[0]*px+vm[4]*py+vm[8]*pz+vm[12];
                    float vy=vm[1]*px+vm[5]*py+vm[9]*pz+vm[13];
                    float vz=vm[2]*px+vm[6]*py+vm[10]*pz+vm[14];
                    float limx=1.3f*tx,limy=1.3f*ty;
                    float bx=vx/vz,by=vy/vz;
                    if(bx<-limx)bx=-limx;if(bx>limx)bx=limx;if(by<-limy)by=-limy;if(by>limy)by=limy;
                    // J: projection Jacobian (column-major 3x3), matches CUDA
                    float J00=fx/vz,J11=fy/vz,J02=-(fx*vx)/(vz*vz),J12=-(fy*vy)/(vz*vz);
                    // W = view rotation transpose (matches CUDA: glm::mat3(vm[0],vm[4],vm[8], vm[1],vm[5],vm[9], vm[2],vm[6],vm[10]))
                    float W00=vm[0],W01=vm[4],W02=vm[8],W10=vm[1],W11=vm[5],W12=vm[9],W20=vm[2],W21=vm[6],W22=vm[10];
                    // T = W * J; columns 0,1 used for 2D cov
                    float a0=W00*J00+W01*0.f+W02*J02,a1=W10*J00+W11*0.f+W12*J02,a2=W20*J00+W21*0.f+W22*J02;
                    float b0=W00*0.f+W01*J11+W02*J12,b1=W10*0.f+W11*J11+W12*J12,b2=W20*0.f+W21*J11+W22*J12;
                    const float* c3=mPre[(size_t)i].cov3D;
                    float c00=c3[0],c01=c3[1],c02=c3[2],c11=c3[3],c12=c3[4],c22=c3[5];
                    // cov2D = T^T * Sigma * T (2x2 upper-left), with small low-pass filter for numerical stability
                    float cv00=a0*(a0*c00+a1*c01+a2*c02)+a1*(a0*c01+a1*c11+a2*c12)+a2*(a0*c02+a1*c12+a2*c22)+0.03f;
                    float cv01=a0*(b0*c00+b1*c01+b2*c02)+a1*(b0*c01+b1*c11+b2*c12)+a2*(b0*c02+b1*c12+b2*c22);
                    float cv11_=b0*(b0*c00+b1*c01+b2*c02)+b1*(b0*c01+b1*c11+b2*c12)+b2*(b0*c02+b1*c12+b2*c22)+0.03f;
                    float det=cv00*cv11_-cv01*cv01;
                    auto& p=mGp[(size_t)i];p.pos[0]=px;p.pos[1]=py;p.pos[2]=pz;p.color[0]=cr;p.color[1]=cg;p.color[2]=cb;p.color[3]=alpha;
                    if(det<=1e-12f){p.conic[0]=1.f;p.conic[1]=0.f;p.conic[2]=1.f;p.sigma=1.f;}
                    else{float id=1.f/det;p.conic[0]=cv11_*id;p.conic[1]=-cv01*id;p.conic[2]=cv00*id;float mid=0.5f*(cv00+cv11_),vmr=mid*mid-det;float l1=mid+sqrtf(vmr>0.1f?vmr:0.1f);p.sigma=sqrtf(l1>0.f?l1:0.f);}
                    uint32_t k;memcpy(&k,&dw,4);k^=(k>>31)?0xFFFFFFFFu:0x80000000u;
                    mKeys[(size_t)i]=(uint16_t)((~k)>>17);
                }
                curDone=fc;
                myDone.store(fc,std::memory_order_release);
            }
        });
    }
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    if(mUbo==VK_NULL_HANDLE)return;
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // ── VP matrix ──
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    if(mUseOriginal){
        // ── ORIGINAL MODE: main-thread compute, no thread pool ──
        for(uint32_t i=0;i<mN;i++){
            auto& r=mRaw[(size_t)i];
            float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
            float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
            float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
            float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
            if(dw<0.2f){mGp[(size_t)i].sigma=0.f;mKeys[(size_t)i]=0;continue;}
            float ndcX=cv/dw,ndcY=ct/dw;
            if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;mKeys[(size_t)i]=0;continue;}
            float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
            float inv=1.f/sqrtf(dx*dx+dy*dy+dz*dz);dx*=inv;dy*=inv;dz*=inv;
            float cr,cg,cb;evalSH(dx,dy,dz,r.sh_dc,r.sh_rest,cr,cg,cb);
            float alpha=1.f/(1.f+expf(-r.opacity));
            // Match CUDA transformPoint4x3: t = V^T * [px,py,pz,1] (column-major view matrix)
            float vx=vm[0]*px+vm[4]*py+vm[8]*pz+vm[12];
            float vy=vm[1]*px+vm[5]*py+vm[9]*pz+vm[13];
            float vz=vm[2]*px+vm[6]*py+vm[10]*pz+vm[14];
            float limx=1.3f*tx,limy=1.3f*ty;
            float bx=vx/vz,by=vy/vz;
            if(bx<-limx)bx=-limx;if(bx>limx)bx=limx;if(by<-limy)by=-limy;if(by>limy)by=limy;
            // J: projection Jacobian (column-major 3x3), matches CUDA
            float J00=fx/vz,J11=fy/vz,J02=-(fx*vx)/(vz*vz),J12=-(fy*vy)/(vz*vz);
            // W = view rotation transpose (matches CUDA: glm::mat3(vm[0],vm[4],vm[8], vm[1],vm[5],vm[9], vm[2],vm[6],vm[10]))
            float W00=vm[0],W01=vm[4],W02=vm[8],W10=vm[1],W11=vm[5],W12=vm[9],W20=vm[2],W21=vm[6],W22=vm[10];
            // T = W * J; columns 0,1 used for 2D cov
            float a0=W00*J00+W01*0.f+W02*J02,a1=W10*J00+W11*0.f+W12*J02,a2=W20*J00+W21*0.f+W22*J02;
            float b0=W00*0.f+W01*J11+W02*J12,b1=W10*0.f+W11*J11+W12*J12,b2=W20*0.f+W21*J11+W22*J12;
            const float* c3=mPre[(size_t)i].cov3D;
            float c00=c3[0],c01=c3[1],c02=c3[2],c11=c3[3],c12=c3[4],c22=c3[5];
            // cov2D = T^T * Sigma * T (2x2 upper-left), with small low-pass filter for numerical stability
            float cv00=a0*(a0*c00+a1*c01+a2*c02)+a1*(a0*c01+a1*c11+a2*c12)+a2*(a0*c02+a1*c12+a2*c22)+0.03f;
            float cv01=a0*(b0*c00+b1*c01+b2*c02)+a1*(b0*c01+b1*c11+b2*c12)+a2*(b0*c02+b1*c12+b2*c22);
            float cv11_=b0*(b0*c00+b1*c01+b2*c02)+b1*(b0*c01+b1*c11+b2*c12)+b2*(b0*c02+b1*c12+b2*c22)+0.03f;
            float det=cv00*cv11_-cv01*cv01;
            auto& p=mGp[(size_t)i];p.pos[0]=px;p.pos[1]=py;p.pos[2]=pz;p.color[0]=cr;p.color[1]=cg;p.color[2]=cb;p.color[3]=alpha;
            if(det<=1e-12f){p.conic[0]=1.f;p.conic[1]=0.f;p.conic[2]=1.f;p.sigma=1.f;}
            else{float id=1.f/det;p.conic[0]=cv11_*id;p.conic[1]=-cv01*id;p.conic[2]=cv00*id;float mid=0.5f*(cv00+cv11_),vmr=mid*mid-det;float l1=mid+sqrtf(vmr>0.1f?vmr:0.1f);p.sigma=sqrtf(l1>0.f?l1:0.f);}
            uint32_t k;memcpy(&k,&dw,4);k^=(k>>31)?0xFFFFFFFFu:0x80000000u;
            mKeys[(size_t)i]=(uint16_t)((~k)>>17);
        }
        // Sort with std::sort (original behavior)
        for(uint32_t i=0;i<mN;i++)mKi[i]=i;
        std::sort(mKi.begin(),mKi.begin()+mN,[&](uint32_t a,uint32_t b){return mKeys[a]<mKeys[b];});
        // Upload ALL gaussians in sorted order (no compact)
        for(uint32_t i=0;i<mN;i++) mCompactVtx[i]=mGp[mKi[i]];
        memcpy(mVtxPtr,mCompactVtx.data(),mN*sizeof(GPoint));
        float vp16[16];for(int c=0;c<4;c++)for(int r=0;r<4;r++)vp16[c*4+r]=VP[c][r];memcpy(mUboPtr,vp16,64);
        vkCmdBindPipeline(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,mPipe);
        vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,mLayout,0,1,&mDS,0,nullptr);
        VkDeviceSize off=0;vkCmdBindVertexBuffers(cmd,0,1,&mVtx,&off);
        VkViewport vp{0,(float)mH,(float)mW,-(float)mH,0,1};VkRect2D sc{{0,0},{mW,mH}};
        vkCmdSetViewport(cmd,0,1,&vp);vkCmdSetScissor(cmd,0,1,&sc);
        vkCmdDraw(cmd,mN,1,0,0);
        return;
    }

    // ── OPTIMIZED MODE: thread pool + counting sort + compact VBO ──
    // ── Set frame params + wake thread pool ──
    mFVM=vm;mFCam=cam;mFFx=fx;mFFy=fy;mFTx=tx;mFTy=ty;mFVP=VP;mFN=(int)mN;
    int fc=mFrameCounter.fetch_add(1,std::memory_order_release)+1;

    // ── Busy-wait for all workers ──
    for(int t=0;t<mNumThreads;t++){
        while(mWorkerDone[t].load(std::memory_order_acquire)!=fc)std::this_thread::yield();
    }

    // ── Sort ──
    for(uint32_t i=0;i<mN;i++)mKi[i]=i;
    if(mUseStdSort){
        // Reference mode: std::sort with full 32-bit key (no precision loss)
        std::sort(mKi.begin(),mKi.begin()+mN,[&](uint32_t a,uint32_t b){return mKeys[a]<mKeys[b];});
    }else{
        countingSort16(mKeys,mKi,mSortBuf,mN);
        std::swap(mKi,mSortBuf);
    }

    // ── Compact: sorted alive GPoints → VBO ──
    uint32_t dc=0;
    for(uint32_t i=0;i<mN;i++){uint32_t it=mKi[i];if(mGp[it].sigma>0.f)mCompactVtx[dc++]=mGp[it];}
    memcpy(mVtxPtr,mCompactVtx.data(),dc*sizeof(GPoint));
    float vp16[16];for(int c=0;c<4;c++)for(int r=0;r<4;r++)vp16[c*4+r]=VP[c][r];memcpy(mUboPtr,vp16,64);

    // ── Non-indexed draw ──
    vkCmdBindPipeline(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,mPipe);
    vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,mLayout,0,1,&mDS,0,nullptr);
    VkDeviceSize off=0;vkCmdBindVertexBuffers(cmd,0,1,&mVtx,&off);
    VkViewport vp{0,(float)mH,(float)mW,-(float)mH,0,1};VkRect2D sc{{0,0},{mW,mH}};
    vkCmdSetViewport(cmd,0,1,&vp);vkCmdSetScissor(cmd,0,1,&sc);
    vkCmdDraw(cmd,dc,1,0,0);
}
