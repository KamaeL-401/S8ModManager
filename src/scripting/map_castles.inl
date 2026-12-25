// 전국도 6판에 쓰는 전장 성. 북방, 중원, 강남, 서부, 습지 순서.
struct MapCastles {
  using Site=std::array<float,12>;
  struct Part { UINT region, texture, first, count, vertex; bool cutout; };
  std::vector<Part> parts;
  std::vector<MapLod::Levels> lod;
  std::array<std::vector<Site>,5> gardens;
  std::vector<ComPtr<ID3D11ShaderResourceView>> colors;
  ComPtr<ID3D11Buffer> vertices,indices,sites;
  // 그림자용 간소화 판. 지역마다 잘라내기 장식을 뺀 부품을 하나로 잇는다.
  ComPtr<ID3D11Buffer> shadowVertices,shadowIndices;
  std::array<std::array<UINT,2>,5> shadows{};

  bool load(ID3D11Device *device,const std::vector<Site>& cities,bool low,bool shadow) {
    struct Model { UINT archive,offset,size,vb,ib,parts,buffers,count,material,images[15]; };
    constexpr Model models[]{
      {0x25c0f86b,2310224,4858940,2368,4491416,4858328,3,8,0x19287892,
        {69039072,68385632,67845024,68904896,43586944,43121792,44693984,69168144}},
      {0x0e53daa9,2792144,8973884,2560,7873208,8973212,3,9,0x19287892,
        {66275840,65008176,65705248,43586944,43121792,65570960,66407392,67042512,44693984}},
      {0x8b2b2be8,3055456,6435920,2688,5671780,6435160,4,10,0x19287892,
        {70921648,69572416,70316096,70179920,43586944,43121792,44693984,71051952,71856000,74884384}},
      {0x4e49d66d,4657424,5954724,2240,5223060,5954084,4,8,0x19287892,
        {74884384,71856000,73523392,73196736,43586944,43121792,44693984,75224320}},
      {0x90905d47,5151152,7158768,2336,6253044,7158128,4,8,0x19287892,
        {50266576,49879712,49408608,73196736,50401328,43121792,44693984,50560176}}
    };

    std::vector<CityTrees::Vertex> vb;
    std::vector<UINT> ib;
    std::vector<std::byte> model,image;
    std::vector<std::uint64_t> keys;

    for(UINT n=0;n<std::size(models);++n) {
      const auto& m=models[n];
      model.resize(m.size);
      if(script_engine_invoke(scripting::Operation::ReadArchiveResource,m.archive,m.offset,model.data(),
          m.size)!=m.size ||
         std::memcmp(model.data(),"_M1G9300",8))return false;

      UINT v=m.vb,i=m.ib;
      struct Buffer { UINT start,n,index,count; } buffers[4]{};
      constexpr float centerZ[]{357.724f,-41.506f,-102.31f,-102.31f,-102.31f};
      constexpr float scale=4.8f/12597.21f;

      for(UINT b=0;b<m.buffers;++b) {
        UINT vh[4],ih[3];
        if(v>m.ib-16 || i>m.parts-12)return false;

        std::memcpy(vh,model.data()+v,16);
        std::memcpy(ih,model.data()+i,12);
        v+=16;
        i+=12;
        if(vh[1]!=48 || (ih[1]!=16 && ih[1]!=32) || vh[2]>(m.ib-v)/48 || ih[0]>(m.parts-i)/(ih[1]/8))return false;

        buffers[b]={static_cast<UINT>(vb.size()),vh[2],static_cast<UINT>(ib.size()),ih[0]};
        for(UINT j=0;j<vh[2];++j,v+=48) {
          float p[8];
          std::memcpy(p,model.data()+v,sizeof p);
          auto pack=[](float f){return static_cast<std::int8_t>(std::round(std::clamp(f,-1.f,1.f)*127));};
          vb.push_back({(p[0]+13.917f)*scale,(centerZ[n]-p[2])*scale,p[1]*scale,{pack(p[3]),pack(-p[5]),pack(p[4]),0},
              p[6],p[7]});
        }

        ib.resize(ib.size()+ih[0]);
        const UINT bytes=ih[1]/8;
        for(UINT j=0;j<ih[0];++j,i+=bytes)
          std::memcpy(&ib[buffers[b].index+j],model.data()+i,bytes);
        i=(i+3)&~3u;
      }

      const UINT base=static_cast<UINT>(colors.size());
      for(UINT k=0;k<m.count;++k) {
        UINT s[14];
        std::memcpy(s,model.data()+m.parts+56*k,56);
        if(s[1]>=m.buffers || s[7]!=s[1] || s[6]>=m.count)return false;

        const auto& b=buffers[s[1]];
        if(s[12]>b.count || s[13]>b.count-s[12])return false;

        for(UINT j=0;j<s[13];++j)if(ib[b.index+s[12]+j]>=b.n)return false;
        const UINT first=b.index+s[12];
        UINT count=s[13];

        // 전장 공용 목재 두 종류는 목책, 매달린 함정, 벽 위 방책과 임시 목탑이다.
        const UINT texture=m.images[s[6]];
        if(texture==43586944 || texture==43121792)count=0;
        if(n==4 && s[6]==1) {
          // 습지형만 성루와 같은 부분 메시에 방어 시설이 끼어 있다.
          if(count!=55863*3)return false;

          // 각 변의 안팎 문틀, 성루와 모서리 탑, 마지막 중앙 건물의 삼각형 범위만 유지한다.
          constexpr UINT spans[][2]{
            {532,628},{916,1012},{1300,2966},
            {6302,6398},{6686,6782},{7070,8156},
            {11456,11552},{11840,11936},{12224,13310},
            {16610,16706},{16994,17090},{17378,19044},
            {54674,55863}};

          count=0;
          for(const auto& span:spans) {
            const UINT length=(span[1]-span[0])*3;
            std::memmove(ib.data()+first+count,ib.data()+first+span[0]*3,length*sizeof(UINT));
            count+=length;
          }
        }

        if(s[6]==7) {
          // 마당 그림 하단의 수관 두 종류. 수평 판은 버리고 직교하는 두 판에서 밑동과 높이를 얻는다.
          count=0;
          UINT upright=0;

          for(UINT j=0;j<s[13];j+=3) {
            const auto& a=vb[b.start+ib[first+j]];
            const auto& c=vb[b.start+ib[first+j+1]];
            const auto& d=vb[b.start+ib[first+j+2]];
            if(std::min({a.v,c.v,d.v})>.82f && std::max({a.v,c.v,d.v})>.94f && std::max({a.u,c.u,d.u})<.71f) {
              if(std::max({a.v,c.v,d.v})>.98f && upright++%4==0) {
                const float x=(std::min({a.x,c.x,d.x})+std::max({a.x,c.x,d.x}))*.5f;
                const float y=(std::min({a.y,c.y,d.y})+std::max({a.y,c.y,d.y}))*.5f;
                const float z=std::min({a.z,c.z,d.z});
                const float h=std::max({a.z,c.z,d.z})-z;
                const float angle=x*17+y*31,cs=h*std::cos(angle),sn=h*std::sin(angle);
                gardens[n].push_back({cs,-sn,0,x,sn,cs,0,y,0,0,h*1.18f,z-.012f});
              }

              continue;
            }

            for(UINT t=0;t<3;++t)ib[first+count++]=ib[first+j+t];
          }
        }

        if(count)parts.push_back({n,base+s[6],first,count,b.start,s[6]==7});
        const UINT archive=m.material;
        const auto key=(std::uint64_t{archive}<<32)|m.images[k];
        auto found=std::find(keys.begin(),keys.end(),key);

        if(found!=keys.end()) {
          auto shared=colors[found-keys.begin()];
          colors.push_back(shared);
          keys.push_back(key);
          continue;
        }

        keys.push_back(key);
        const auto size=script_engine_invoke(scripting::Operation::ReadArchiveResource,archive,m.images[k],nullptr,0);
        const bool bc1=size==43744 || size==174816 || size==699104;
        if(!bc1 && size!=349576 && size!=1398152)return false;

        image.resize(static_cast<size_t>(size));
        if(script_engine_invoke(scripting::Operation::ReadArchiveResource,archive,m.images[k],image.data(),
            static_cast<UINT>(size))!=size ||
           std::memcmp(image.data(),"GT1G0600",8) || image[37]!=(bc1?std::byte{0x59}:std::byte{0x5f}))return false;

        UINT width=size==43744?256:(size==174816 || size==349576)?512:1024;
        auto data=std::span<const std::byte>(image).subspan(56);

        while(low && width>256) {
          data=data.subspan(width*width/(bc1?2:1));
          width/=2;
        }

        // 성은 선형 변환 전 지도 색상 버퍼에 그린다. 나무는 변환 뒤 그린다.
        colors.emplace_back();
        if(!BattleMapEnvironment::compressed(device,colors.back(),data,
            bc1?DXGI_FORMAT_BC1_UNORM:DXGI_FORMAT_BC7_UNORM,width,1,width==256?7:width==512?8:9))return false;
      }
    }

    const auto fullParts=parts;
    const auto fullVertices=vb;
    const auto fullIndices=ib;
    if(low || shadow) {
      // 성 폭의 약 1/512 단위로 같은 위치를 같은 점에 맞춘다. 재질 경계의
      // 법선과 그림 좌표는 따로 보존하고, 면적이 사라진 장식은 올리지 않는다.
      // 그림자는 윤곽만 필요해 더 성기게 합친다.
      const float grid=shadow?24.f:112.f;
      std::vector<UINT> remap(vb.size(),UINT_MAX),indicesLow;
      std::vector<CityTrees::Vertex> verticesLow;

      for(auto &v:vb) {
        v.x=std::round(v.x*grid);
        v.y=std::round(v.y*grid);
        v.z=std::round(v.z*grid);
      }

      UINT original=0;
      for(auto &part:parts) {
        const UINT first=static_cast<UINT>(indicesLow.size());
        original+=part.count;
        if(part.count%3)return false;

        for(UINT j=part.first;j<part.first+part.count;j+=3) {
          const UINT a=part.vertex+ib[j],b=part.vertex+ib[j+1],c=part.vertex+ib[j+2];
          const auto &p=vb[a],&q=vb[b],&r=vb[c];
          const float x=q.x-p.x,y=q.y-p.y,z=q.z-p.z,u=r.x-p.x,v=r.y-p.y,w=r.z-p.z;
          if(y*w==z*v && z*u==x*w && x*v==y*u)continue;

          for(UINT id:{a,b,c}) {
            if(remap[id]==UINT_MAX) {
              remap[id]=static_cast<UINT>(verticesLow.size());
              auto point=vb[id];
              point.x/=grid;
              point.y/=grid;
              point.z/=grid;
              verticesLow.push_back(point);
            }

            indicesLow.push_back(remap[id]);
          }
        }

        part.vertex=0;
        part.first=first;
        part.count=static_cast<UINT>(indicesLow.size())-first;
      }

      vb.swap(verticesLow);
      ib.swap(indicesLow);
      log_background((low?L"전국도 하 성 5종 삼각형 ":L"전국도 그림자 성 5종 삼각형 ")+std::to_wstring(original/3)
          +L" → "+std::to_wstring(ib.size()/3));
    }

    auto upload=[&](const auto& data,UINT bind,ComPtr<ID3D11Buffer>& buffer) {
      const D3D11_BUFFER_DESC desc{static_cast<UINT>(data.size()*sizeof(data[0])),D3D11_USAGE_IMMUTABLE,bind};
      const D3D11_SUBRESOURCE_DATA source{data.data()};
      return SUCCEEDED(device->CreateBuffer(&desc,&source,&buffer));
    };

    if(shadow) {
      std::vector<UINT> joined;
      for(UINT region=0;region<shadows.size();++region) {
        const UINT first=static_cast<UINT>(joined.size());
        for(const auto &part:parts)
          if(part.region==region && !part.cutout)
            joined.insert(joined.end(),ib.begin()+part.first,ib.begin()+part.first+part.count);
        shadows[region]={first,static_cast<UINT>(joined.size())-first};
      }

      if(!upload(vb,D3D11_BIND_VERTEX_BUFFER,shadowVertices) || !upload(joined,D3D11_BIND_INDEX_BUFFER,shadowIndices))
          return false;

      parts=fullParts;
      vb=fullVertices;
      ib=fullIndices;
    }

    for(const auto &part:parts)
      lod.push_back(MapLod::build(vb.data()+part.vertex,part.first,part.count,ib));
    return upload(vb,D3D11_BIND_VERTEX_BUFFER,vertices) && upload(ib,D3D11_BIND_INDEX_BUFFER,indices) &&
           upload(cities,D3D11_BIND_VERTEX_BUFFER,sites);
  }
};
