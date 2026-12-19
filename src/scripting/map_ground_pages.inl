// 전국도 6판의 지면 두 장. 낮은 해상도는 항상 두고 원본 두 단계만 교체한다.
struct GroundPages {
  static constexpr UINT capacity=56, side=16, extent=544;
  ComPtr<ID3D11Texture2D> pages, table;
  ComPtr<ID3D11ShaderResourceView> views[2];
  ComPtr<ID3D11PixelShader> shader;
  std::shared_ptr<MappedFile> source;
  const std::byte *levels[2][2]{};
  std::array<UINT,side*side> slots{};
  std::array<UINT,capacity> owners{};
  std::vector<std::byte> scratch;
  bool initialize(ID3D11Device *dev) {
    D3D11_TEXTURE2D_DESC d{extent,extent,2,capacity*2,DXGI_FORMAT_BC7_UNORM,{1,0},
                          D3D11_USAGE_DEFAULT,D3D11_BIND_SHADER_RESOURCE};
    if(FAILED(dev->CreateTexture2D(&d,nullptr,&pages)) ||
       FAILED(dev->CreateShaderResourceView(pages.Get(),nullptr,&views[0])))return false;
    d.Width=d.Height=side;
    d.MipLevels=d.ArraySize=1;
    d.Format=DXGI_FORMAT_R32_UINT;
    owners.fill(UINT_MAX);
    scratch.resize(extent*extent);
    D3D11_SUBRESOURCE_DATA data{slots.data(),side*4};
    return SUCCEEDED(dev->CreateTexture2D(&d,&data,&table)) &&
           SUCCEEDED(dev->CreateShaderResourceView(table.Get(),nullptr,&views[1]));
  }

  void upload(ID3D11DeviceContext *ctx,UINT tile,UINT slot) {
    // 압축 블록을 그대로 복사한다. 지도 양 끝은 기존 반복 표본 방식과 맞춘다.
    for(UINT layer=0;layer<2;++layer)for(UINT mip=0;mip<2;++mip) {
      const UINT stride=2048>>mip, blocks=136>>mip, inner=128>>mip;
      const UINT x=(tile%side*inner+stride-(4>>mip))%stride;
      const UINT y=(tile/side*inner+stride-(4>>mip))%stride;
      const UINT run=(std::min)(blocks,stride-x);
      for(UINT row=0;row<blocks;++row) {
        auto *dst=scratch.data()+row*blocks*16;
        auto *src=levels[layer][mip]+((y+row)%stride)*stride*16;
        std::memcpy(dst,src+x*16,run*16);
        if(run<blocks)std::memcpy(dst+run*16,src,(blocks-run)*16);
      }
      ctx->UpdateSubresource(pages.Get(),slot*4+layer*2+mip,nullptr,scratch.data(),blocks*16,0);
    }
  }

  void update(ID3D11DeviceContext *ctx,const float *m) {
    std::array<std::pair<float,UINT>,side*side> order;
    UINT count=0;
    for(UINT tile=0;tile<side*side;++tile) {
      const float x=(float(tile%side)+.5f)*37.5f,y=570-(float(tile/side)+.5f)*37.5f;
      const float px=m[0]*x+m[1]*y+m[2]*6+m[3],py=m[4]*x+m[5]*y+m[6]*6+m[7];
      const float w=m[12]*x+m[13]*y+m[14]*6+m[15];
      const float dx=std::abs(px)-18.75f*(std::abs(m[0])+std::abs(m[1]))-12*std::abs(m[2]);
      const float dy=std::abs(py)-18.75f*(std::abs(m[4])+std::abs(m[5]))-12*std::abs(m[6]);
      if(w>0 && dx<1.25f*w && dy<1.25f*w)
        order[count++]={(dx>w||dy>w?100.f:0.f)+(px*px+py*py)/(w*w),tile};
    }
    std::sort(order.begin(),order.begin()+count);
    count=(std::min)(capacity,count);
    std::array<bool,side*side> keep{};
    for(UINT i=0;i<count;++i)keep[order[i].second]=true;
    UINT slot=0,loaded=0;
    for(UINT i=0;i<count && loaded<6;++i) {
      const UINT tile=order[i].second;
      if(slots[tile])continue;
      while(slot<capacity && owners[slot]!=UINT_MAX && keep[owners[slot]])++slot;
      if(slot==capacity)break;
      if(owners[slot]!=UINT_MAX)slots[owners[slot]]=0;
      upload(ctx,tile,slot);
      owners[slot]=tile;
      slots[tile]=slot+1;
      ++loaded;
    }
    if(loaded)ctx->UpdateSubresource(table.Get(),0,nullptr,slots.data(),side*4,0);
  }
};
