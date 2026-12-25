// 최상 지도의 그리기용 정점만 보정한다. 수면과 이동 판정의 높이는 유지한다.
namespace river_bank {
struct Point { float x,y,z; };
struct Triangle { Point a,b,c; };
struct Sample { float z,water,next; };

template<class Draws,class Materials,class Blocks>
size_t soften(const Draws &draws,const Materials &materials,Blocks &blocks,
              const std::byte *vertices,const std::byte *indices, unsigned vertexCount) {
  // 수면 삼각형을 두 칸 단위로 묶어 각 지형 정점 바로 위의 수위를 찾는다.
  constexpr int side=300;
  std::vector<std::vector<Triangle>> bins(side*side);
  auto cell=[](float v){return int(std::clamp(v*.5f,0.f,299.f));};

  for(const auto &d:draws) {
    if(materials[d.material].blend!=7)continue;
    for(unsigned k=0;k+2<d.count;k+=3) {
      unsigned index[3];
      std::memcpy(index,indices+4ull*(d.index+k),sizeof index);
      Point p[3];

      for(int j=0;j<3;++j) {
        if(index[j]>=vertexCount-d.vertex)return 0;
        std::memcpy(&p[j],vertices+24ull*(d.vertex+index[j]),sizeof(Point));
      }

      auto [a,b,c]=p;
      const int x0=cell((std::min)({a.x,b.x,c.x})),x1=cell((std::max)({a.x,b.x,c.x}));
      const int y0=cell((std::min)({a.y,b.y,c.y})),y1=cell((std::max)({a.y,b.y,c.y}));
      for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x)
        bins[y*side+x].push_back({a,b,c});
    }
  }

  // 지도 여섯째 판의 세밀한 격자. 같은 위치를 공유하는 인접 구역은 같은 결과를 쓴다.
  constexpr int row=8192;
  auto key=[](Point p){
    return int(std::lround((p.x+.04170045f)/.0834009f))+
                              row*int(std::lround((p.y-.04814121f)/.09628242f));
  };

  std::unordered_map<int,Sample> bank;
  auto visit=[&](auto action){
    for(size_t i=0;i<draws.size();++i)if(draws[i].material==0) {
      auto &block=blocks[i];
      for(unsigned j=0;j<block.vertexBytes;j+=24) {
        Point p;
        std::memcpy(&p,block.bytes.data()+j,sizeof p);
        const auto &bin=bins[cell(p.y)*side+cell(p.x)];
        if(!bin.empty())action(p,bin,block.bytes.data()+j+8);
      }
    }
  };

  visit([&](Point p,const auto &bin,std::byte*){
    for(const auto &[a,b,c]:bin) {
      const float dx=b.x-a.x,dy=b.y-a.y,ex=c.x-a.x,ey=c.y-a.y;
      const float det=dx*ey-dy*ex;
      if(std::abs(det)<1e-7f)continue;

      const float u=((p.x-a.x)*ey-(p.y-a.y)*ex)/det;
      const float v=((p.y-a.y)*dx-(p.x-a.x)*dy)/det;
      if(u<0 || v<0 || u+v>1)continue;

      const float water=a.z+u*(b.z-a.z)+v*(c.z-a.z)+.018f;
      if(std::abs(p.z-water)<1.5f)bank.emplace(key(p),Sample{p.z,water,p.z});
      break;
    }
  });
  // 이웃이 완전한 곳에서 높이를 평활화한다. 수면에서 멀어질수록 원래 높이를 유지한다.
  for(int step=0;step<2;++step) {
    for(auto &[id,s]:bank) {
      const float distance=std::abs(s.z-s.water);
      if(distance>=.48f)continue;

      const int stride=
          bank.contains(id+1) || bank.contains(id-1) || bank.contains(id+row) || bank.contains(id-row) ? 1 : 4;
      float sum=0,weight=0;

      for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x) {
        auto it=bank.find(id+stride*(x+y*row));
        if(it==bank.end())continue;

        const auto &n=it->second;
        const float h=n.z-n.water,w=float((2-std::abs(x))*(2-std::abs(y)));
        sum+=w*h;
        weight+=w;
      }

      if(weight==16) {
        const float t=std::clamp((.48f-distance)/.36f,0.f,1.f);
        s.next=s.z+std::clamp(s.water+sum/weight-s.z,-.027f,.027f)*t*t*(3-2*t);
      }
    }

    for(auto &[id,s]:bank)s.z=s.next;
  }

  size_t changed=0;
  visit([&](Point p,const auto &,std::byte *z){
    auto it=bank.find(key(p));
    if(it==bank.end())return;

    const float height=it->second.z;
    if(std::abs(height-p.z)>.055f || height==p.z)return;

    std::memcpy(z,&height,4);
    ++changed;
  });
  return changed;
}
}

