// 강가 윤곽 그림. 땅 격자(0.33칸)와 수면이 만나는 선은 톱니가 되므로, 높이 차이를 흐려
// 만든 매끈한 선으로 물을 자른다. 이동 판정의 높이는 바꾸지 않는다.
namespace river_shore {
constexpr int side=4096;
constexpr float cellSize=600.f/side;
constexpr int lakeSide=1024;
constexpr std::int8_t openWater=-127; // 강이 아닌 곳(바다). 셰이더는 원래 수면을 그대로 쓴다.
struct Corner { float x,y,z; };

// 나중에 덧붙인 호수와 어귀(64~66번)는 땅 격자에 맞춰 잘렸고 물가가 절벽이라 원래대로 둔다.
template<class Materials>
bool river(const Materials &materials,unsigned id) { return materials[id].blend==7 && id<64; }

struct Shore {
  std::vector<std::int8_t> field;
  std::vector<std::array<std::uint8_t,2>> kinds; // 호수 자리, 바다와 가까운 정도. 물빛을 나눈다.
  std::unordered_map<unsigned,Corner> moved; // 바깥으로 옮긴 강 면 정점(전체 번호)
  size_t adjusted{};
};

// 바다까지의 거리(칸 단위). 바다 면은 강바닥과 호수에도 있으므로 폭이 reach 의 두 배를 넘는 물만 바다로 본다.
template<class Draws,class Blocks,class Kinds>
std::vector<float> seaDistance(const Draws &draws,const Blocks &blocks,const Kinds &kinds) {
  constexpr int count=lakeSide*lakeSide,scale=side/lakeSide;
  std::vector<std::uint8_t> sea(count);

  for(size_t i=0;i<draws.size();++i)if(draws[i].material==1) {
    const auto &block=blocks[i];
    for(unsigned k=0;k+2<draws[i].count;k+=3) {
      std::uint16_t index[3];
      std::memcpy(index,block.bytes.data()+block.vertexBytes+2ull*k,6);

      for(auto n:index) {
        Corner p;
        std::memcpy(&p,block.bytes.data()+24u*n,sizeof p);
        const int x=int(p.x/(cellSize*scale)),y=int(p.y/(cellSize*scale));
        if(p.z<-.2f && x>=0 && x<lakeSide && y>=0 && y<lakeSide && !kinds[y*lakeSide+x][0])sea[y*lakeSide+x]=1;
      }
    }
  }

  constexpr float step=cellSize*scale,reach=3.5f;
  const auto distance=[&](auto inside) {
    std::vector<float> away(count);
    for(int i=0;i<count;++i)away[i]=inside(i)?0.f:1e6f;

    const auto relax=[&](int at,int x,int y,float cost) {
      if(x>=0 && x<lakeSide && y>=0 && y<lakeSide)away[at]=(std::min)(away[at],away[y*lakeSide+x]+cost);
    };

    for(int dir:{-1,1})for(int n=0;n<count;++n) {
      const int at=dir<0?n:count-1-n,x=at%lakeSide,y=at/lakeSide;
      relax(at,x+dir,y,step);
      relax(at,x,y+dir,step);
      relax(at,x-1,y+dir,step*1.414f);
      relax(at,x+1,y+dir,step*1.414f);
    }

    return away;
  };

  const auto depth=distance([&](int i){return !sea[i];});
  auto away=distance([&](int i){return depth[i]>=reach;});
  for(auto &v:away)v=(std::max)(0.f,v-reach);

  return away;
}

// 어귀에서는 물을 자르거나 넓히지 않고 원래 해안을 쓴다.
inline bool beside(const std::vector<float> &away,float x,float y) {
  const auto cell=[](float v){return std::clamp(int(v*lakeSide/600),0,lakeSide-1);};
  return away[cell(y)*lakeSide+cell(x)]<1.5f;
}

// 강 면이 강둑까지 닿지 않는 곳이 있다. 가장자리를 바깥으로 넓히고 남는 물은 윤곽으로 자른다.
template<class Draws,class Materials>
bool widen(const Draws &draws,const Materials &materials,const std::byte *vertices,const std::byte *indices,
           unsigned vertexCount,const std::vector<float> &away,std::unordered_map<unsigned,Corner> &moved) {
  constexpr float margin=.7f;
  struct Edge { int a,b; float nx,ny; int uses; };
  std::unordered_map<std::uint64_t,int> welded;
  std::unordered_map<std::uint64_t,Edge> edges;
  std::unordered_map<unsigned,int> ids;
  std::vector<std::array<float,2>> push;

  for(const auto &d:draws)if(river(materials,d.material))
    for(unsigned k=0;k+2<d.count;k+=3) {
      Corner p[3];
      int id[3];

      for(int j=0;j<3;++j) {
        unsigned index;
        std::memcpy(&index,indices+4ull*(d.index+k+j),4);
        if(index>=vertexCount-d.vertex)return false;

        index+=d.vertex;
        std::memcpy(p+j,vertices+24ull*index,sizeof(Corner));
        const auto place=std::uint64_t(std::uint32_t(std::lround(p[j].x*64)))<<32|std::uint32_t(std::lround(p[j].y*64));
        id[j]=welded.emplace(place,int(push.size())).first->second;
        if(id[j]==int(push.size()))push.push_back({});
        ids[index]=id[j];
        moved[index]=p[j];
      }

      for(int j=0;j<3;++j) {
        const int a=j,b=(j+1)%3,c=(j+2)%3;
        float nx=p[b].y-p[a].y,ny=p[a].x-p[b].x;
        const float length=std::hypot(nx,ny);
        if(id[a]==id[b] || length<1e-4f)continue;

        const float sign=nx*(p[c].x-p[a].x)+ny*(p[c].y-p[a].y)>0?-1.f:1.f;
        const auto [low,high]=std::minmax(id[a],id[b]);
        auto &edge=edges.try_emplace(std::uint64_t(low)<<32|unsigned(high),
            Edge{low,high,sign*nx/length,sign*ny/length,0}).first->second;
        ++edge.uses;
      }
    }

  for(const auto &[key,edge]:edges)if(edge.uses==1)
    for(int id:{edge.a,edge.b}) {
      push[id][0]+=edge.nx;
      push[id][1]+=edge.ny;
    }

  for(auto it=moved.begin();it!=moved.end();) {
    const auto [x,y]=push[ids[it->first]];
    const float length=std::hypot(x,y);
    if(length<.1f || beside(away,it->second.x,it->second.y)){
      it=moved.erase(it);
      continue;
    }

    it->second.x+=x/length*margin;
    it->second.y+=y/length*margin;
    ++it;
  }

  return true;
}

// 삼각형 안에 중심이 든 칸마다 번호와 높이를 넘긴다.
template<class Visit>
void raster(const Corner &a,const Corner &b,const Corner &c,Visit visit) {
  const float dx=b.x-a.x,dy=b.y-a.y,ex=c.x-a.x,ey=c.y-a.y,det=dx*ey-dy*ex;
  if(std::abs(det)<1e-7f)return;

  const auto first=[](float v){return std::clamp(int(std::ceil(v/cellSize-.5f)),0,side);};
  const int x0=first((std::min)({a.x,b.x,c.x})),x1=first((std::max)({a.x,b.x,c.x})+cellSize);
  const int y0=first((std::min)({a.y,b.y,c.y})),y1=first((std::max)({a.y,b.y,c.y})+cellSize);

  for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x) {
    const float px=(x+.5f)*cellSize-a.x,py=(y+.5f)*cellSize-a.y;
    const float u=(px*ey-py*ex)/det,v=(py*dx-px*dy)/det;
    if(u>=-1e-4f && v>=-1e-4f && u+v<=1.0001f)visit(y*side+x,a.z+u*(b.z-a.z)+v*(c.z-a.z));
  }
}

template<class Draws,class Materials,class Blocks>
Shore build(const Draws &draws,const Materials &materials,Blocks &blocks,
            const std::byte *vertices,const std::byte *indices,unsigned vertexCount) {
  constexpr float dry=1e9f,rise=.018f,range=.15f; // rise 는 map-battle.hlsl 의 waterRise
  Shore shore;
  shore.kinds.resize(lakeSide*lakeSide);

  for(const auto &d:draws)if(d.material==64 || d.material==65)
    for(unsigned k=0;k+2<d.count;k+=3) {
      Corner p[3];
      for(int j=0;j<3;++j) {
        unsigned index;
        std::memcpy(&index,indices+4ull*(d.index+k+j),4);
        if(index>=vertexCount-d.vertex)return {};

        std::memcpy(p+j,vertices+24ull*(d.vertex+index),sizeof(Corner));
      }

      raster(p[0],p[1],p[2],[&](int at,float){
        // 물가까지 같은 색이 닿게 한 칸 넓힌다.
        constexpr int scale=side/lakeSide;
        const int x=at%side/scale,y=at/side/scale;
        for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx)
          if(x+dx>=0 && x+dx<lakeSide && y+dy>=0 && y+dy<lakeSide)shore.kinds[(y+dy)*lakeSide+x+dx][0]=255;
      });
    }

  const auto away=seaDistance(draws,blocks,shore.kinds);
  for(int i=0;i<lakeSide*lakeSide;++i)shore.kinds[i][1]=std::uint8_t(255*std::clamp(1-away[i]/6,0.f,1.f));
  if(!widen(draws,materials,vertices,indices,vertexCount,away,shore.moved))return {};

  constexpr int tile=16,tiles=side/tile;
  std::vector<std::uint8_t> wetTiles(tiles*tiles);
  std::vector<float> water(side*side,dry);

  for(const auto &d:draws)if(river(materials,d.material))
    for(unsigned k=0;k+2<d.count;k+=3) {
      Corner p[3];
      for(int j=0;j<3;++j) {
        unsigned index;
        std::memcpy(&index,indices+4ull*(d.index+k+j),4);
        index+=d.vertex;
        const auto it=shore.moved.find(index);
        if(it!=shore.moved.end())p[j]=it->second;
        else std::memcpy(p+j,vertices+24ull*index,sizeof(Corner));
      }

      raster(p[0],p[1],p[2],[&](int at,float z){
        water[at]=water[at]==dry?z+rise:(std::max)(water[at],z+rise);
        wetTiles[at/side/tile*tiles+at%side/tile]=1;
      });
    }

  // 강 면이 닿는 땅 삼각형만 남긴다.
  struct Face { unsigned block; std::uint16_t corner[3]; };
  std::vector<Face> faces;
  std::vector<float> gap(side*side,dry);

  const auto corner=[&](const Face &f,int j){
    Corner p;
    std::memcpy(&p,blocks[f.block].bytes.data()+24u*f.corner[j],sizeof p);
    return p;
  };

  for(size_t i=0;i<draws.size();++i)if(draws[i].material==0) {
    const auto &block=blocks[i];
    for(unsigned k=0;k+2<draws[i].count;k+=3) {
      Face f{unsigned(i)};
      std::memcpy(f.corner,block.bytes.data()+block.vertexBytes+2ull*k,6);
      const Corner p[]{corner(f,0),corner(f,1),corner(f,2)};
      if(std::none_of(p,p+3,[&](const Corner &c){
        const auto cell=[](float v){return std::clamp(int(v/(cellSize*tile)),0,tiles-1);};
        return wetTiles[cell(c.y)*tiles+cell(c.x)]!=0;
      }))continue;

      bool wet=false;
      raster(p[0],p[1],p[2],[&](int at,float z){
        if(water[at]==dry || beside(away,(at%side+.5f)*cellSize,(at/side+.5f)*cellSize))return;
        // 땅 쪽 상한을 낮춰 윤곽을 0.15칸쯤 바깥에 둔다. 물 없는 비탈이 남지 않고 좁은 강도 끊기지 않는다.
        gap[at]=std::clamp((z-water[at])/range,-1.f,.5f);
        wet=true;
      });
      if(wet)faces.push_back(f);
    }
  }

  // 표준편차 약 0.35칸. 값이 없는 칸은 빼고 평균해 강 면의 끝을 물가로 오인하지 않게 한다.
  constexpr int radius=6;
  float kernel[radius+1];
  for(int i=0;i<=radius;++i)kernel[i]=std::exp(-i*i/(2*2.4f*2.4f));

  // 강에서 떨어진 16칸 묶음은 건너뛴다. 강 면 바로 바깥은 안쪽 값을 이어 물 조각이 남지 않게 한다.
  std::vector<std::uint8_t> active(tiles*tiles);
  for(int y=radius;y<side-radius;++y)for(int x=radius;x<side-radius;++x)if(gap[y*side+x]!=dry)
    for(int q:{y-radius,y+radius})for(int p:{x-radius,x+radius})active[q/tile*tiles+p/tile]=1;

  const auto blur=[&](const std::vector<float> &in,int stride) {
    std::vector<float> out(side*side,dry);
    for(int t=0;t<tiles*tiles;++t)if(active[t]) {
      const int left=t%tiles*tile,top=t/tiles*tile;
      for(int y=(std::max)(top,radius);y<(std::min)(top+tile,side-radius);++y)
        for(int x=(std::max)(left,radius);x<(std::min)(left+tile,side-radius);++x) {
          const int at=y*side+x;
          float sum=0,weight=0;

          for(int i=-radius;i<=radius;++i) {
            const float v=in[at+i*stride];
            if(v==dry)continue;

            const float w=kernel[std::abs(i)];
            sum+=w*v;
            weight+=w;
          }

          if(weight>0)out[at]=sum/weight;
        }
    }

    return out;
  };

  const auto smooth=blur(blur(gap,1),side);
  shore.field.assign(side*side,openWater);
  for(int i=0;i<side*side;++i)
    if(smooth[i]!=dry)shore.field[i]=std::int8_t(std::lround(std::clamp(smooth[i],-.94f,1.f)*127));

  // 새 물가 안에서 수면 위로 솟은 땅은 물을 가리므로 그 삼각형의 정점만 수면 아래로 내린다.
  constexpr int row=8192;
  const auto key=[](const Corner &p){
    return int(std::lround((p.x+.04170045f)/.0834009f))+
                                          row*int(std::lround((p.y-.04814121f)/.09628242f));
  };

  std::unordered_map<int,float> level;
  for(const auto &f:faces) {
    const Corner p[]{corner(f,0),corner(f,1),corner(f,2)};
    float depth=dry;
    raster(p[0],p[1],p[2],[&](int at,float z){
      if(water[at]!=dry && smooth[at]<.12f && z>water[at]-.02f)depth=(std::min)(depth,water[at]-.02f);
    });

    // 높은 절벽까지 끌어내리면 검은 계단이 생긴다. 그런 곳은 원래 땅이 물을 가리게 둔다.
    if(depth==dry || (std::max)({p[0].z,p[1].z,p[2].z})>depth+.5f)continue;

    for(const auto &c:p)if(c.z>depth) {
      const auto [it,fresh]=level.emplace(key(c),depth);
      if(!fresh)it->second=(std::min)(it->second,depth);
    }
  }

  // 강 안쪽의 얕은 바닥은 물빛에 다각형으로 비치므로 깊게 내린다.
  for(const auto &f:faces)for(int j=0;j<3;++j) {
    const Corner c=corner(f,j);
    const int x=int(c.x/cellSize),y=int(c.y/cellSize);
    if(x<0 || y<0 || x>=side || y>=side)continue;

    const int at=y*side+x;
    if(water[at]!=dry && smooth[at]<-.6f && c.z>water[at]-.8f)level.insert_or_assign(key(c),water[at]-.8f);
  }

  // 반대로 물가 바깥에 남은 낮은 땅은 물 없는 구덩이로 보이므로 수면 바로 위까지 올린다.
  for(const auto &f:faces)for(int j=0;j<3;++j) {
    const Corner c=corner(f,j);
    const int x=int(c.x/cellSize),y=int(c.y/cellSize);
    if(x<0 || y<0 || x>=side || y>=side)continue;

    const int at=y*side+x;
    if(water[at]!=dry && smooth[at]!=dry && smooth[at]>0 && c.z<water[at]+.01f)level.emplace(key(c),water[at]+.01f);
  }

  // 성긴 격자의 변 위에 놓인 촘촘한 정점도 같은 직선에 맞춘다. 두 격자 사이가 벌어지지 않는다.
  std::unordered_map<int,float> seams;
  for(const auto &f:faces)for(int j=0;j<3;++j) {
    const Corner a=corner(f,j),b=corner(f,(j+1)%3);
    const int ka=key(a),kb=key(b);
    const auto ia=level.find(ka),ib=level.find(kb);
    if(ia==level.end() && ib==level.end())continue;

    const int dx=kb%row-ka%row,dy=kb/row-ka/row,parts=(std::max)(std::abs(dx),std::abs(dy));
    if(parts<2 || dx%parts || dy%parts)continue;

    const float za=ia==level.end()?a.z:ia->second,zb=ib==level.end()?b.z:ib->second;
    for(int k=1;k<parts;++k)seams[ka+k*(dx/parts+row*(dy/parts))]=za+(zb-za)*k/parts;
  }

  for(size_t i=0;i<draws.size();++i)if(draws[i].material==0) {
    auto &block=blocks[i];
    for(unsigned j=0;j<block.vertexBytes;j+=24) {
      Corner p;
      std::memcpy(&p,block.bytes.data()+j,sizeof p);
      const auto cell=[](float v){return std::clamp(int(v/(cellSize*tile)),0,tiles-1);};
      if(!active[cell(p.y)*tiles+cell(p.x)])continue;

      const int k=key(p);
      const auto seam=seams.find(k);
      const auto it=level.find(k);
      if(seam==seams.end() && it==level.end())continue;

      const float z=seam!=seams.end()?seam->second:it->second;
      std::memcpy(block.bytes.data()+j+8,&z,4);
      ++shore.adjusted;
    }
  }

  return shore;
}
}
