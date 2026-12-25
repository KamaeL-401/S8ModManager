// 전국도 6판의 성문 좌표(roads.bin, 도시 번호 순). 가장 가까운 성문의 권역을 따른다.
struct CityTrees {
  struct Batch { UINT instance, count, tree; };
  struct Part { UINT index, count; };
  struct Vertex { float x,y,z; std::int8_t normal[4]; float u,v; };

  static_assert(sizeof(Vertex)==24);
  ComPtr<ID3D11Buffer> vertices, indices;
  std::array<Part,18> parts{};
  std::array<MapLod::Levels,18> lod{};
  std::array<ComPtr<ID3D11ShaderResourceView>,18> colors;

  static int species(UINT material) {
    if(material>=43 && material<=63)return static_cast<int>((material-43)%3);
    switch(material) {
    case 40: case 68: return 0;
    case 67: case 69: return 1;
    case 70: case 71: return 2;
    default: return -1;
    }
  }

  static int regionAt(float x,float y) {
    struct Gate { int x,y,region; };
    static constexpr Gate gates[]{
      {449,478,1},{367,464,1},{346,468,1},{342,440,1},{322,411,1},{353,421,1},{386,408,1},{354,402,1},
      {298,448,1},{289,406,1},{384,369,0},{359,373,0},{328,396,0},{320,378,0},{307,359,0},{338,353,0},
      {318,305,0},{287,371,0},{255,367,0},{206,367,0},{136,387,1},{90,435,1},{400,334,0},{95,411,1},
      {174,346,3},{152,361,3},{116,289,3},{233,295,3},{139,320,3},{167,280,3},{50,231,4},{273,344,0},
      {270,332,0},{264,321,0},{299,277,2},{226,329,3},{262,277,2},{281,236,2},{257,196,2},{214,240,2},
      {303,187,2},{363,311,0},{349,292,2},{399,304,2},{442,289,2},{432,266,2},{324,255,2},{351,236,2},
      {113,205,4},{80,185,4},{166,124,4},{339,406,1},{329,446,1},{330,413,1},{342,414,1},{382,388,0},
      {302,391,0},{138,413,1},{113,414,1},{149,205,4},{102,242,4},{330,208,2},{400,209,2},{323,144,2},
      {240,130,4},{165,321,3},{248,286,2}
    };

    float nearest=FLT_MAX;
    int region=0;

    for (auto gate:gates) {
      const float dx=x-gate.x,dy=y-gate.y,d=dx*dx+dy*dy;
      if(d<nearest){
        nearest=d;
        region=gate.region;
      }
    }

    return region;
  }

  static UINT tree(float x,float y,int species) {
    // 중원, 북방, 강남, 서촉, 남만. 6번부터는 줄기와 잎이 연속한 두 재질이다.
    constexpr UINT kinds[][3]{{0,1,2},{3,4,5},{6,8,8},{10,10,10},{12,14,16}};
    const auto region=regionAt(x,y);
    return kinds[region][species];
  }

  bool geometry(ID3D11Device *device) {
    std::vector<Vertex> vb;
    std::vector<std::uint16_t> ib;
    std::vector<std::byte> model;

    auto read=[&](UINT archive,UINT offset,int size) {
      model.resize(size);
      return script_engine_invoke(scripting::Operation::ReadArchiveResource,archive,offset,model.data(),size)==size &&
             !std::memcmp(model.data(),"_M1G9300",8);
    };

    auto part=[&](UINT id,UINT pos,UINT stride,UINT n,UINT index,UINT count,UINT base,float x,float z,float scale) {
      const UINT first=static_cast<UINT>(vb.size());
      parts[id]={static_cast<UINT>(ib.size()),count};

      // 북방 수종은 같은 높이에서 잎이 좁아 수평 폭만 조금 넓힌다.
      const float aspect=id>=3 && id<6?1.18f:1.f;
      const float width=scale*aspect;

      for(UINT j=0;j<n;++j) {
        float p[27];
        std::memcpy(p,model.data()+pos+j*stride,stride);
        auto snorm=[](float f){return static_cast<std::int8_t>(std::round(std::clamp(f,-1.f,1.f)*127));};
        const UINT uv=stride==48?6:21;
        vb.push_back({(p[0]-x)*width,(p[2]-z)*width,p[1]*scale,
          {snorm(p[3]/aspect),snorm(p[5]/aspect),snorm(p[4]),0},p[uv],p[uv+1]});
      }

      for(UINT j=0;j<count;++j) {
        std::uint16_t k;
        std::memcpy(&k,model.data()+index+j*2,2);
        if(k<base || k>=base+n)return false;

        ib.push_back(static_cast<std::uint16_t>(first+k-base));
      }

      return true;
    };

    // 묶음에 들어 있는 나무는 한 그루씩 밑동을 원점으로 옮긴다.
    if(!read(0xe4ee2c88,2527808,52336) ||
       !part(0,2240+165*108,108,94,50224+279*2,201,165,-206.67f,164.53f,.88f/706) ||
       !part(1,2240+259*108,108,94,50224+480*2,201,259,215.02f,169.90f,.81f/892) ||
       !part(2,2240+353*108,108,90,50224+681*2,210,353,-356.27f,-67.82f,1.f/826) ||
       !read(0x500979c7,2598624,54244) ||
       !part(3,1892,108,94,51928,201,0,-173.13f,179.48f,.88f/706) ||
       !part(4,1892+188*108,108,94,51928+402*2,201,188,215.02f,169.90f,.81f/892) ||
       !part(5,1892+282*108,108,90,51928+603*2,210,282,-356.27f,-67.82f,1.f/826))return false;

    struct Pair {
      UINT archive,offset,size,trunk,indices,count,leaves,leafIndices,leafCount; float height;
    };

    constexpr Pair pairs[]{
      {0x79d2df49,4650624,214692,1783,192332,9177,974,210700,1878,1423},
      {0x79d2df49,4925280,364356,1419,345068,1869,2550,348820,7650,1230},
      {0x0eb7920a,5895840,346776,1990,327332,5208,2132,337760,4389,1602},
      {0xa39c44cb,3048528,107728,220,100784,534,821,101864,2814,1321},
      {0xa39c44cb,3099456,52348,37,49124,168,424,49472,1320,1233},
      {0xa39c44cb,3125008,107952,189,101132,540,838,102224,2745,1137}
    };

    UINT id=6;
    for(auto &p:pairs) {
      const float scale=.9f/p.height;
      if(!read(p.archive,p.offset,p.size) ||
         !part(id,1356,48,p.trunk,p.indices,p.count,0,0,0,scale) ||
         !part(id+1,1372+48*p.trunk,108,p.leaves,p.leafIndices,p.leafCount,0,0,0,scale))return false;
      id+=2;
    }

    for(UINT k=0;k<parts.size();++k)
      lod[k]=MapLod::build(vb.data(),parts[k].index,parts[k].count,ib);
    const D3D11_BUFFER_DESC v{static_cast<UINT>(vb.size()*sizeof(Vertex)),D3D11_USAGE_IMMUTABLE,
        D3D11_BIND_VERTEX_BUFFER};
    const D3D11_BUFFER_DESC i{static_cast<UINT>(ib.size()*2),D3D11_USAGE_IMMUTABLE,D3D11_BIND_INDEX_BUFFER};
    const D3D11_SUBRESOURCE_DATA vd{vb.data()},idx{ib.data()};

    return SUCCEEDED(device->CreateBuffer(&v,&vd,&vertices)) && SUCCEEDED(device->CreateBuffer(&i,&idx,&indices));
  }

  bool loadColors(ID3D11Device *device,unsigned season,bool low) {
    // 기본, 여름, 가을, 겨울. 해당 계절의 별도 자료가 없으면 기본색을 유지한다.
    struct Texture { UINT archive,offsets[4]; };
    constexpr Texture textures[]{
      {0xc9f678c2,{104545696,104060528,103797552,104306640}},
      {0xc9f678c2,{105691904,105236880,104959280,105447472}},
      {0xc9f678c2,{106371728,106040240,105902656,106175584}},
      {0x3511c601,{27639840,0,27401520,27596336}},
      {0x3511c601,{28133824,0,27907200,28090432}},
      {0x3511c601,{28506912,0,28377168,28463488}},
      {0x5edb2b83,{121386032}}, {0x5edb2b83,{120556160,119003120,118202544,119949248}},
      {0x5edb2b83,{125287152}}, {0x5edb2b83,{124453312,0,122791040,123641152}},
      {0xf3bfde44,{75069472}}, {0xf3bfde44,{74104640,0,103716816,104738384}},
      {0x88a49105,{65853392}}, {0x88a49105,{64730320,0,175565792}},
      {0x88a49105,{68309760}}, {0x88a49105,{67246528,0,176639472}},
      {0x88a49105,{70937792}}, {0x88a49105,{69642992,0,177702704}}
    };

    std::vector<std::byte> image;
    for(UINT i=0;i<colors.size();++i) {
      auto &t=textures[i];
      const UINT offset=t.offsets[season]?t.offsets[season]:t.offsets[0];
      const bool winter=i>=3 && i<6 && season==3;
      const int size=i>=6?1398152:winter?174816:349576;
      UINT width=i>=6?1024:512,mips=i>=6?9:8,begin=56;

      while(low && width>256) {
        begin+=width*width/(winter?2:1);
        width/=2;
        --mips;
      }

      image.resize(size);
      if(script_engine_invoke(scripting::Operation::ReadArchiveResource,t.archive,offset,image.data(),size)!=size ||
         std::memcmp(image.data(),"GT1G0600",8) ||
         std::memcmp(image.data()+36,i>=6?"\x90\x5f\xaa":winter?"\x80\x59\x99":"\x80\x5f\x99",3) ||
         !BattleMapEnvironment::compressed(device,colors[i],std::span<const std::byte>(image).subspan(begin),
           winter?DXGI_FORMAT_BC1_UNORM_SRGB:DXGI_FORMAT_BC7_UNORM_SRGB,width,1,mips))return false;
    }

    return true;
  }
};

struct RidgeSector {
  using Group=std::vector<std::array<float,12>>;
  std::array<Group,2> rocks;
  std::array<Group,18> trees;
  bool used{};
};

// 같은 그리기 구역 안에서 겹친 나무를 빈 틈으로 옮긴다. 남는 나무는 끝으로
// 모아 도시 나무를 그릴 때만 제외한다. 원래 배치 수와 구역 경계는 유지한다.
std::vector<UINT> balance_forest(std::vector<std::array<float,12>> &rows,
                                 const std::vector<Draw> &draws,const std::byte *roads,size_t bytes,
                                 std::vector<RidgeSector> *ridges=nullptr) {
  std::vector<UINT> counts;
  for(const auto &draw:draws)counts.push_back(draw.instances);
  constexpr size_t start=12+68*4;
  if(bytes<start || std::memcmp(roads,"W67E",4))return counts;

  UINT w,h;
  std::memcpy(&w,roads+4,4);
  std::memcpy(&h,roads+8,4);
  if(w<3 || h<3 || w>1800 || h>1800 || bytes!=start+size_t(w)*h*6)return counts;

  const auto *cost=roads+start+w*h*4;
  constexpr int side=600;
  std::vector<UINT> heads(side*side,UINT_MAX),links(rows.size(),UINT_MAX);
  std::vector<bool> spare(rows.size());

  auto insert=[&](UINT id) {
    auto &p=rows[id];
    auto &head=heads[int(p[7])*side+int(p[3])];
    links[id]=head;
    head=id;
  };

  auto visit=[&](float x,float y,int radius,auto test) {
    for(int v=(std::max)(0,int(y)-radius);v<=(std::min)(side-1,int(y)+radius);++v)
      for(int u=(std::max)(0,int(x)-radius);u<=(std::min)(side-1,int(x)+radius);++u)
        for(UINT j=heads[v*side+u];j!=UINT_MAX;j=links[j]) {
          const float dx=rows[j][3]-x,dy=rows[j][7]-y;
          test(j,dx*dx+dy*dy);
        }
  };

  for(const auto &draw:draws) {
    if(CityTrees::species(draw.material)<0)continue;
    for(UINT i=draw.instance;i<draw.instance+draw.instances;++i) {
      const auto &p=rows[i];
      if(!(p[3]>=0 && p[7]>=0 && p[3]<side && p[7]<side && p[10]>0 && p[11]>-1))continue;

      visit(p[3],p[7],1,[&](UINT j,float d){
        if(d<.17f*.17f && std::abs(p[11]-rows[j][11])<.12f)spare[i]=true;
      });
      if(!spare[i])insert(i);
    }
  }

  for(size_t k=0;k<draws.size();++k) {
    const auto &draw=draws[k];
    if(CityTrees::species(draw.material)<0)continue;

    const UINT end=draw.instance+draw.instances;
    UINT slot=draw.instance;

    for(UINT i=draw.instance;i<end;++i) {
      while(slot<end && !spare[slot])++slot;
      if(slot==end)break;

      const auto &p=rows[i];
      if(spare[i] || !(p[3]>=0 && p[7]>=0 && p[3]<side && p[7]<side && p[10]>0 && p[11]>=0))continue;

      UINT other=UINT_MAX;
      float nearest=1.65f*1.65f;
      int nearby=0;
      visit(p[3],p[7],2,[&](UINT j,float d) {
        if(d<1)++nearby;
        if(j>=draw.instance && j<end && d>1.04f*1.04f && d<nearest){
          nearest=d;
          other=j;
        }
      });
      if(nearby>3 || other==UINT_MAX)continue;

      const auto &q=rows[other];
      const float x=(p[3]+q[3])*.5f,y=(p[7]+q[7])*.5f;
      const int u=int(x*3+.5f),v=int(y*3+.5f);
      if(u<1 || v<1 || u>=int(w)-1 || v>=int(h)-1)continue;

      const UINT cell=v*w+u;
      float z;
      std::memcpy(&z,roads+start+cell*4,4);
      if(z<0 || std::abs(z-p[11])>.24f || std::abs(z-q[11])>.24f)continue;

      bool clear=true;
      visit(x,y,1,[&](UINT,float d){if(d<.49f*.49f)clear=false;});
      for(int dy=-1;dy<=1;++dy)
        for(int dx=-1;dx<=1;++dx)
          if((cost[int(cell)+dy*int(w)+dx]&std::byte{1})!=std::byte{})clear=false; // 길 1, 물길 3
      if(!clear)continue;

      auto &moved=rows[slot];
      moved[3]=x;
      moved[7]=y;
      moved[11]=z;
      spare[slot]=false;
      insert(slot);
    }
  }

  if(ridges) {
    // 한 칸에 세 점인 높이 표를 따라 암벽은 등고선에 맞추고 숲은 빈 곳으로 확장한다.
    auto elevation=[&](int i) {
      float z;
      std::memcpy(&z,roads+start+4ull*i,4);
      return z;
    };

    for(int top=7;top<int(h)-7;top+=96)for(int left=7;left<int(w)-7;left+=96) {
      RidgeSector sector;
      for(int v=top;v<(std::min)(top+96,int(h)-7);++v)
        for(int u=left;u<(std::min)(left+96,int(w)-7);++u) {
          const int i=v*w+u;
          UINT seed=UINT(i)*2654435761u;
          seed=(seed^(seed>>16))*2246822519u;
          if((seed&7)!=0 || cost[i]!=std::byte{})continue;

          const float z=elevation(i);
          if(z<=.22f)continue;

          const float dx=elevation(i+3)-elevation(i-3),dy=elevation(i+3*w)-elevation(i-3*w);
          const float slope=std::hypot(dx,dy);
          const float x=u/3.f,y=v/3.f;
          const bool cliff=(seed&63)==0 && slope>.16f && slope<2.4f && z>1.1f;
          const int margin=cliff?6:2;
          bool clear=true;

          for(int r=-margin;r<=margin && clear;++r)for(int q=-margin;q<=margin;++q)
            if(cost[i+r*int(w)+q]!=std::byte{}){
              clear=false;
              break;
            }

          if(!clear)continue;

          const float variation=float(seed>>24)/255.f;
          if(cliff) {
            const float angle=std::atan2(dx,-dy)+float((seed>>8)&255)*.003f-.38f;
            const float c=std::cos(angle),s=std::sin(angle);
            const float size=1.5f+variation*1.5f;
            const float height=size*(.65f+.43f*(std::min)(slope,1.6f));
            sector.rocks[0].push_back({c*size,-s*size*.84f,0,x,s*size,c*size*.84f,0,y,0,0,height,z-height*.31f});

            if(seed&128) {
              const float side=(seed&256)?.45f:-.45f;
              const int j=i+int(std::round(c*side*size*3))+int(w)*int(std::round(s*side*size*3));
              sector.rocks[1]
                  .push_back({c*size,-s*size,0,x+c*side*size,s*size,c*size,0,y+s*side*size,0,0,height*.83f,
                    elevation(j)-height*.27f});
            }
          } else if(slope<1.55f) {
            bool close=false,forest=false;
            visit(x,y,2,[&](UINT,float d){
              close|=d<.42f*.42f;
              forest|=d<3.24f;
            });
            if(close || (!forest && (slope<.09f || (seed&8))))continue;

            const float angle=float((seed>>8)&65535)*.0000958738f;
            const float size=1.05f+variation*.57f;
            const float c=std::cos(angle)*size,s=std::sin(angle)*size;
            const UINT kind=CityTrees::tree(x,y,(seed>>16)%3);
            sector.trees[kind].push_back({c,s,0,x,-s,c,0,y,0,0,size,z-.045f});
          } else continue;

          sector.used=true;
        }

      if(sector.used)ridges->push_back(std::move(sector));
    }
  }

  // 모든 이웃 검색이 끝난 뒤에만 순서를 바꾼다.
  for(size_t k=0;k<draws.size();++k) {
    const auto &draw=draws[k];
    if(CityTrees::species(draw.material)<0)continue;

    UINT next=draw.instance;
    for(UINT i=next;i<draw.instance+draw.instances;++i)
      if(!spare[i]) {
        if(next!=i)std::swap(rows[next],rows[i]);
        ++next;
      }

    if(next>draw.instance)counts[k]=next-draw.instance;
  }

  return counts;
}
