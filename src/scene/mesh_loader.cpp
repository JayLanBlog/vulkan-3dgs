#include "mesh_loader.h"
#include "gaussian_renderer.h"
#include <fstream>
#include <sstream>
#include <cstring>
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <vector>

static float shDCtoColor(float dc) {
    float c = dc * 0.28209479177387814f + 0.5f;
    c = std::max(0.0f, std::min(1.0f, c));
    return std::pow(c, 1.0f / 2.2f);
}

MeshData MeshLoader::loadPLY(const std::string& path) {
    MeshData mesh;
    std::ifstream ss(path, std::ios::binary);
    if (!ss) throw std::runtime_error("failed to open: " + path);
    std::string line;
    bool isBinary=false, hasNormals=false, hasColors=false, hasSHColors=false;
    size_t vertexCount=0, faceCount=0, shColorOffset=0, vertexStride=0, curOff=0;
    std::vector<std::pair<std::string,size_t>> props;
    while (std::getline(ss,line)) {
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        if(line.find("binary_little")!=std::string::npos) isBinary=true;
        else if(line.find("element vertex")!=std::string::npos){std::istringstream is(line); std::string d; is>>d>>d>>vertexCount;}
        else if(line.find("element face")!=std::string::npos){std::istringstream is(line); std::string d; is>>d>>d>>faceCount;}
        else if(line.find("property")!=std::string::npos){std::istringstream is(line); std::string pr,t,n; is>>pr>>t>>n; size_t s=4; if(t=="uchar"||t=="char")s=1; else if(t=="ushort"||t=="short")s=2; else if(t=="double")s=8; props.push_back({n,s}); if(n=="nx"||n=="ny"||n=="nz")hasNormals=true; if(n=="red"||n=="green"||n=="blue"||n=="r"||n=="g"||n=="b")hasColors=true; if(n=="f_dc_0"){hasSHColors=true; shColorOffset=curOff;} curOff+=s;}
        if(line.find("end_header")!=std::string::npos) break;
    }
    vertexStride=curOff;
    if(vertexCount==0) throw std::runtime_error("no vertices");
    mesh.positions.resize(vertexCount); mesh.normals.resize(vertexCount); mesh.texcoords.resize(vertexCount);
    if(hasColors||hasSHColors) mesh.colors.resize(vertexCount); mesh.hasColors=hasColors||hasSHColors;
    if(isBinary){
        std::vector<char> vd(vertexCount*vertexStride);
        if(!ss.read(vd.data(),vd.size())) throw std::runtime_error("read error");
        for(size_t i=0;i<vertexCount;++i){char*b=vd.data()+i*vertexStride; mesh.positions[i]=glm::vec3(*(float*)(b),*(float*)(b+4),*(float*)(b+8)); mesh.boundingBox.min=glm::min(mesh.boundingBox.min,mesh.positions[i]); mesh.boundingBox.max=glm::max(mesh.boundingBox.max,mesh.positions[i]); mesh.normals[i]=glm::vec3(0,1,0); if(hasSHColors&&shColorOffset+8<vertexStride) mesh.colors[i]=glm::vec3(shDCtoColor(*(float*)(b+shColorOffset)),shDCtoColor(*(float*)(b+shColorOffset+4)),shDCtoColor(*(float*)(b+shColorOffset+8)));}
        for(size_t i=0;i<faceCount;++i){uint8_t nv; if(!ss.read((char*)&nv,1))break; for(int j=0;j<nv;++j){uint32_t idx; if(!ss.read((char*)&idx,4))break; if(idx<vertexCount)mesh.indices.push_back(idx);}}
    }else{ /* ASCII fallback omitted */ }
    if(faceCount==0&&mesh.positions.size()>0){
        mesh.isPointCloud=true; auto sz=mesh.boundingBox.max-mesh.boundingBox.min;
        float ms=glm::max(sz.x,glm::max(sz.y,sz.z)); mesh.pointSize=ms*0.008f;
        auto oP=mesh.positions, oC=mesh.colors; mesh.positions.clear(); mesh.normals.clear(); mesh.colors.clear(); mesh.offsets.clear(); mesh.indices.clear();
        glm::vec2 qo[4]={{-1,-1},{1,-1},{1,1},{-1,1}};
        for(size_t i=0;i<oP.size();++i){uint32_t b=(uint32_t)mesh.positions.size(); glm::vec3 c=i<oC.size()?oC[i]:glm::vec3(1); for(int j=0;j<4;j++){mesh.positions.push_back(oP[i]); mesh.normals.push_back(glm::vec3(0,0,1)); mesh.colors.push_back(c); mesh.offsets.push_back(qo[j]);} mesh.indices.push_back(b+0);mesh.indices.push_back(b+1);mesh.indices.push_back(b+2); mesh.indices.push_back(b+0);mesh.indices.push_back(b+2);mesh.indices.push_back(b+3);}
        mesh.hasColors=oC.size()>0;
    }
    std::cout << "  PLY: " << mesh.positions.size() << "v " << mesh.indices.size()/3 << "t" << (mesh.hasColors?" (colors)":"") << std::endl;
    if(mesh.positions.empty()) throw std::runtime_error("empty"); if(mesh.indices.size()<3) mesh.indices.clear();
    return mesh;
}

// Load full 3DGS data including SH coefficients for per-frame color
std::vector<GaussianRenderer::RawGaussian> MeshLoader::load3DGSRaw(const std::string& path) {
    std::vector<GaussianRenderer::RawGaussian> out;
    std::ifstream ss(path, std::ios::binary);
    if (!ss) return out;
    std::string line; size_t vc=0, coff=0;
    bool inVertex=true;
    struct P{std::string n;size_t s,o;}; std::vector<P> ps;
    while(std::getline(ss,line)){
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        if(line.find("element vertex")!=std::string::npos){std::istringstream is(line);std::string d;is>>d>>d>>vc;inVertex=true;}
        else if(line.find("element face")!=std::string::npos){inVertex=false;}
        else if(line.find("property")!=std::string::npos && inVertex){std::istringstream is(line);std::string d,t,n;is>>d>>t>>n;size_t s=4;if(t=="uchar")s=1;else if(t=="ushort"||t=="short")s=2;else if(t=="double")s=8;ps.push_back({n,s,coff});coff+=s;}
        if(line.find("end_header")!=std::string::npos)break;
    }
    if(vc==0||vc>5000000) return out;
    auto fp=[&](const std::string& n)->const P*{for(auto&p:ps)if(p.n==n)return&p;return nullptr;};
    auto gf=[](const char*b,size_t o)->float{return*(float*)(b+o);};
    std::vector<char> vd(vc*coff);
    if(!ss.read(vd.data(),vd.size())) throw std::runtime_error("read error");
    out.resize(vc);
    for(size_t i=0;i<vc;++i){
        const char*b=vd.data()+i*coff; auto&r=out[i];
        if(auto*p=fp("x"))r.pos[0]=gf(b,p->o); if(auto*p=fp("y"))r.pos[1]=gf(b,p->o); if(auto*p=fp("z"))r.pos[2]=gf(b,p->o);
        if(auto*p=fp("opacity"))r.opacity=gf(b,p->o);
        if(auto*p=fp("scale_0"))r.scale[0]=expf(gf(b,p->o)); if(auto*p=fp("scale_1"))r.scale[1]=expf(gf(b,p->o)); if(auto*p=fp("scale_2"))r.scale[2]=expf(gf(b,p->o));
        if(auto*p=fp("rot_0"))r.rot[0]=gf(b,p->o); if(auto*p=fp("rot_1"))r.rot[1]=gf(b,p->o); if(auto*p=fp("rot_2"))r.rot[2]=gf(b,p->o); if(auto*p=fp("rot_3"))r.rot[3]=gf(b,p->o);
        if(auto*p=fp("f_dc_0"))r.sh_dc[0]=gf(b,p->o); if(auto*p=fp("f_dc_1"))r.sh_dc[1]=gf(b,p->o); if(auto*p=fp("f_dc_2"))r.sh_dc[2]=gf(b,p->o);
        memset(r.sh_rest,0,sizeof(r.sh_rest));
        for(int j=0;j<45;j++){char nm[32];snprintf(nm,sizeof(nm),"f_rest_%d",j);if(auto*p=fp(nm))r.sh_rest[j]=gf(b,p->o);}
    }
    // Debug first gaussian
    if(!out.empty()){auto&r=out[0];std::cout<<"  DBG[0]: pos=("<<r.pos[0]<<","<<r.pos[1]<<","<<r.pos[2]<<") op="<<r.opacity<<" sc=("<<r.scale[0]<<","<<r.scale[1]<<","<<r.scale[2]<<") rot=("<<r.rot[0]<<","<<r.rot[1]<<","<<r.rot[2]<<","<<r.rot[3]<<") dc=("<<r.sh_dc[0]<<","<<r.sh_dc[1]<<","<<r.sh_dc[2]<<")"<<std::endl;}
    std::cout << "  [3DGS] Loaded " << out.size() << " gaussians (full SH deg 3)" << std::endl;
    return out;
}
