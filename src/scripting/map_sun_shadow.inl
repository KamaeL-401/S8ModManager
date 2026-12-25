// 외출 지도 「중」의 그림자. 가장 가벼운 나무와 간소화한 성만 햇빛 쪽에서 본 깊이로 그린다.
struct SunShadow {
  static constexpr UINT side=2048;
  ComPtr<ID3D11VertexShader> vertex;
  ComPtr<ID3D11PixelShader> leaf,fog;
  ComPtr<ID3D11Buffer> constants;
  ComPtr<ID3D11DepthStencilView> write;
  ComPtr<ID3D11ShaderResourceView> read;
  ComPtr<ID3D11RasterizerState> raster;
  ComPtr<ID3D11SamplerState> compare;

  bool create(ID3D11Device *device,const std::filesystem::path &dir) {
    auto pixel=[&](const wchar_t *name,ComPtr<ID3D11PixelShader> &shader) {
      map_view_detail::MappedFile f(BattleMapEnvironment::shaderFile(dir,name).c_str());
      return f.size && SUCCEEDED(device->CreatePixelShader(f.data,f.size,nullptr,&shader));
    };

    map_view_detail::MappedFile code(BattleMapEnvironment::shaderFile(dir,L"sunDepth.cso").c_str());
    if(!code.size || FAILED(device->CreateVertexShader(code.data,code.size,nullptr,&vertex)) ||
       !pixel(L"sunLeaf.cso",leaf) || FAILED(device->CreatePixelShader(cityShadow,sizeof(cityShadow),nullptr,&fog)))
       return false;

    const D3D11_TEXTURE2D_DESC desc{side,side,1,1,DXGI_FORMAT_R16_TYPELESS,{1,0},D3D11_USAGE_DEFAULT,
                                    D3D11_BIND_DEPTH_STENCIL|D3D11_BIND_SHADER_RESOURCE};
    D3D11_DEPTH_STENCIL_VIEW_DESC depth{DXGI_FORMAT_D16_UNORM,D3D11_DSV_DIMENSION_TEXTURE2D};
    D3D11_SHADER_RESOURCE_VIEW_DESC view{DXGI_FORMAT_R16_UNORM,D3D11_SRV_DIMENSION_TEXTURE2D};
    view.Texture2D.MipLevels=1;

    D3D11_RASTERIZER_DESC state{D3D11_FILL_SOLID,D3D11_CULL_NONE};
    D3D11_SAMPLER_DESC sample{D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT,D3D11_TEXTURE_ADDRESS_BORDER,
                              D3D11_TEXTURE_ADDRESS_BORDER,D3D11_TEXTURE_ADDRESS_BORDER};
    sample.ComparisonFunc=D3D11_COMPARISON_LESS_EQUAL;
    std::fill_n(sample.BorderColor,4,1.f);
    const D3D11_BUFFER_DESC cb{64,D3D11_USAGE_DYNAMIC,D3D11_BIND_CONSTANT_BUFFER,D3D11_CPU_ACCESS_WRITE};
    ComPtr<ID3D11Texture2D> map;

    return SUCCEEDED(device->CreateTexture2D(&desc,nullptr,&map)) &&
           SUCCEEDED(device->CreateDepthStencilView(map.Get(),&depth,&write)) &&
           SUCCEEDED(device->CreateShaderResourceView(map.Get(),&view,&read)) &&
           SUCCEEDED(device->CreateRasterizerState(&state,&raster)) &&
           SUCCEEDED(device->CreateSamplerState(&sample,&compare)) &&
           SUCCEEDED(device->CreateBuffer(&cb,nullptr,&constants));
  }

  // 화면이 덮는 땅을 감싼다. 크기는 단계로, 중심은 한 점 단위로 맞춰 움직일 때 떨리지 않게 한다.
  bool update(ID3D11DeviceContext *ctx,const float *camera) const {
    const float *right=camera,*up=camera+4,ground=camera[26];
    const float det=right[0]*up[1]-right[1]*up[0];
    if(det==0)return false;

    auto at=[&](float sx,float sy) {
      const float a=sx-right[3],b=sy-up[3]-up[2]*ground;
      return std::array<float,2>{(a*up[1]-right[1]*b)/det,(right[0]*b-a*up[0])/det};
    };

    const auto middle=at(0,0),one=at(1,1),two=at(1,-1);
    const float reach=3+(std::max)(std::hypot(one[0]-middle[0],one[1]-middle[1]),
                                   std::hypot(two[0]-middle[0],two[1]-middle[1]));
    const float radius=std::exp2(std::ceil(std::log2(reach)*4)/4);
    const bool city=camera[35]!=0;
    const float sx=city?camera[16]:.78f,sy=city?camera[17]:.22f,sz=city?camera[18]:.62f;
    const float length=std::hypot(sx,sy,sz),flat=std::hypot(sx,sy);
    const float light[3]{sx/length,sy/length,sz/length};
    const float u[3]{flat>0?-sy/flat:1.f,flat>0?sx/flat:0.f,0};
    const float v[3]{-light[2]*u[1],light[2]*u[0],light[0]*u[1]-light[1]*u[0]};
    const float texel=2*radius/side,range=radius+24;
    auto dot=[&](const float *a){return a[0]*middle[0]+a[1]*middle[1]+a[2]*ground;};
    float data[16]{};
    const float *axes[]{u,v};

    for(int k=0;k<2;++k) {
      for(int j=0;j<3;++j)data[k*4+j]=axes[k][j]/radius;
      data[k*4+3]=-std::round(dot(axes[k])/texel)*texel/radius;
    }

    for(int j=0;j<3;++j)data[8+j]=-light[j]/(2*range);
    data[11]=.5f+dot(light)/(2*range);
    data[12]=1.f/side;
    data[13]=(.07f+1.5f*texel)/(2*range); // 자기 면에 얼룩이 생기지 않게 하는 여유

    return BattleMapEnvironment::upload(ctx,constants.Get(),data,sizeof data);
  }
};
