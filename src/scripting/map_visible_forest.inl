// 외출 시점은 직교 투영이다. 화면의 한 칸 크기가 같은 나무끼리 원작 수종별로 모은다.
struct VisibleForest {
  using Transform=std::array<float,12>;
  struct Group { UINT parent, offset, count, tree, seed; };
  std::vector<Group> groups;
  std::array<std::vector<Transform>,18> visible;
  ComPtr<ID3D11Buffer> buffer;
  UINT first{},width{},height{};
  bool low{};

  static float radius(const Transform &p) {
    return 1.6f*std::max({std::abs(p[0])+std::abs(p[1])+std::abs(p[2]),
      std::abs(p[4])+std::abs(p[5])+std::abs(p[6]),std::abs(p[8])+std::abs(p[9])+std::abs(p[10])});
  }

  bool prepare(ID3D11Device *device,const std::vector<std::vector<CityTrees::Batch>> &forests,
               std::vector<std::array<float,6>> &bounds,
               bool lightweight,UINT w,UINT h,const MapSectors &sectors) {
    low=lightweight;
    width=w;
    height=h;
    UINT total=0;

    for(UINT i=0;i<forests.size();++i) {
      if(forests[i].empty())continue;

      // 빈터 보강 때 원래 경계를 벗어난 나무도 포함한다. 적재된 구역 안의 상대 위치를 쓴다.
      auto &b=bounds[i];
      b={FLT_MAX,FLT_MAX,FLT_MAX,-FLT_MAX,-FLT_MAX,-FLT_MAX};
      const auto &bytes=sectors.blocks[i].bytes;
      const UINT start=forests[i].front().instance;

      for(const auto &batch:forests[i]) {
        groups.push_back({i,batch.instance-start,batch.count,batch.tree,batch.instance});
        total+=batch.count;
      }

      for(size_t offset=0;offset<bytes.size();offset+=sizeof(Transform)) {
        Transform p;
        std::memcpy(p.data(),bytes.data()+offset,sizeof(p));
        const float r=radius(p);

        for(int axis=0;axis<3;++axis) {
          b[axis]=std::min(b[axis],p[axis*4+3]-r);
          b[axis+3]=std::max(b[axis+3],p[axis*4+3]+r);
        }
      }
    }

    D3D11_BUFFER_DESC desc{total*UINT(sizeof(Transform)),D3D11_USAGE_DYNAMIC,D3D11_BIND_VERTEX_BUFFER,
        D3D11_CPU_ACCESS_WRITE};
    return SUCCEEDED(device->CreateBuffer(&desc,nullptr,&buffer));
  }

  void gather(const MapSectors &sectors,const std::vector<std::array<UINT,5>> &args,const float *m) {
    for(auto &list:visible)list.clear();
    const float sx=std::hypot(m[0],m[1],m[2]),sy=std::hypot(m[4],m[5],m[6]);
    const float pixels=.5f*std::min(width*sx,height*sy);

    // 같은 나무가 같은 배율에서 바뀌도록 위치 순번만 쓴다. 수종을 유지하며 솎아낸다.
    const float density=std::clamp(pixels/(low?42.f:28.f),.35f,1.f);
    for(const auto &g:groups) {
      if(!args[g.parent][1])continue;
      const auto *src=sectors.blocks[g.parent].bytes.data()+g.offset*sizeof(Transform);

      for(UINT i=0;i<g.count;++i) {
        const UINT hash=(g.seed+i)*2246822519u;
        if((hash>>16)>=density*65536.f)continue;

        Transform p;
        std::memcpy(p.data(),src+i*sizeof(Transform),sizeof(p));

        // 수관과 기울어진 줄기가 화면 끝에서 먼저 사라지지 않도록 배치 배율만큼 여유를 둔다.
        const float r=radius(p);
        if(std::abs(m[0]*p[3]+m[1]*p[7]+m[2]*p[11]+m[3])>1+sx*r ||
           std::abs(m[4]*p[3]+m[5]*p[7]+m[6]*p[11]+m[7])>1+sy*r)continue;

        visible[g.tree].push_back(p);
      }
    }
  }

  bool update(ID3D11DeviceContext *ctx,const MapSectors &sectors,std::vector<std::array<UINT,5>> &args,const float *m) {
    gather(sectors,args,m);
    D3D11_MAPPED_SUBRESOURCE mapped{};
    if(FAILED(ctx->Map(buffer.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped)))return false;

    UINT base=0;
    for(UINT k=0;k<18u;k+=k<6?1:2) {
      const auto &list=visible[k];
      if(!list.empty())
          std::memcpy(static_cast<Transform*>(mapped.pData)+base,list.data(),list.size()*sizeof(Transform));
      auto &draw=args[first+k];
      draw[1]=static_cast<UINT>(list.size());
      draw[4]=base;

      if(k>=6) {
        args[first+k+1][1]=draw[1];
        args[first+k+1][4]=base;
      }

      base+=draw[1];
    }

    ctx->Unmap(buffer.Get(),0);
    return true;
  }
};
