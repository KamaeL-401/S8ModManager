// Included next to the in-game map renderer. All resources are owned by that map instance.
struct BattleMapEnvironment {
  using Context = ID3D11DeviceContext;
  using Device = ID3D11Device;
  using SRV = ID3D11ShaderResourceView;
  using RTV = ID3D11RenderTargetView;

  struct Surface {
    ComPtr<SRV> read;
    std::array<ComPtr<RTV>, 4> write;
  };

  ComPtr<SRV> shoreField, waterKinds;
  ComPtr<ID3D11PixelShader> shoreCut;
  ComPtr<ID3D11PixelShader> river, light, cloud, composite, radiance, aerial, encodeDepth;
  ComPtr<ID3D11BlendState> aerialBlend;
  ComPtr<ID3D11VertexShader> riverVertex, coastVertex, screenVertex, cloudVertex;
  ComPtr<ID3D11Buffer> riverCB, lightCB, resolveCB;
  std::array<float, 44> riverValues{};
  std::array<float, 148> lightValues{};
  std::array<float, 80> reflectionValues{};
  std::array<ComPtr<SRV>, 7> textures;
  Surface albedo, normal, material, emission, illumination, transmission, cloudMap, opaqueDepth;
  ComPtr<ID3D11SamplerState> clampSampler;
  ComPtr<ID3D11PixelShader> leaf, leafLight, leafResolve;
  ComPtr<ID3D11VertexShader> leafVertex;
  ComPtr<ID3D11GeometryShader> leafTangents;
  ComPtr<ID3D11Buffer> leafCB, cityLeafCB, leafLightCB;
  std::array<float,20> leafValues{};
  std::array<float,148> leafLightValues{};
  std::array<ComPtr<SRV>,3> leafDefaults;
  ComPtr<ID3D11VertexShader> postVertex;
  ComPtr<ID3D11PixelShader> grade, antialias, encodePostDepth, downsample;
  ComPtr<ID3D11Buffer> postCB;
  ComPtr<ID3D11SamplerState> pointClamp;
  ComPtr<SRV> hdrLut, dramaticLut, exposureInfo;
  ComPtr<ID3D11Texture2D> exposureTexture;
  bool dryExposure{};
  Surface hdrScene;
  Surface atmosphereScene, screenHits, hitDistance;
  ComPtr<ID3D11PixelShader> fog, reflections, traceReflection, encodeWaterDepth;
  ComPtr<ID3D11Buffer> fogCB, reflectionCB;
  ComPtr<SRV> fogMask, opticalProfile, brdf;
  ComPtr<ID3D11BlendState> additive;
  float sceneExposure{};
  ComPtr<SRV> roadDistance, roadGround, roadGrid;
  ComPtr<SRV> directRoads, terrainMaterials;
  ComPtr<ID3D11GeometryShader> grassPatch;
  ComPtr<ID3D11PixelShader> grassColor;

  // tools/map-view/roads_layer.py 가 만든 길: 중심까지의 거리 그림과 길바닥 흙 그림.
  bool loadRoads(Device* dev,const std::filesystem::path& dir) {
    map_view_detail::MappedFile file((dir/L"roads.layer").c_str());
    if (file.size<8 || std::memcmp(file.data,"S8ROAD01",8)) return false;

    std::span<const std::byte> data(file.data+8,size_t(file.size-8));
    for (auto* view:{std::addressof(roadDistance),std::addressof(roadGround)}) {
      UINT head[4];
      if (data.size()<sizeof head) return false;

      std::memcpy(head,data.data(),sizeof head);
      data=data.subspan(sizeof head);
      const auto [w,h,mips,format]=head;
      if (!w || !h || w>16384 || h>16384 || !mips || mips>15 ||
          (format!=DXGI_FORMAT_R8_UNORM && format!=DXGI_FORMAT_R8G8B8A8_UNORM)) return false;

      std::array<D3D11_SUBRESOURCE_DATA,15> levels{};
      for (UINT mip=0;mip<mips;++mip) {
        const UINT pitch=(std::max)(1u,w>>mip)*(format==DXGI_FORMAT_R8_UNORM?1:4);
        const size_t bytes=size_t(pitch)*(std::max)(1u,h>>mip);
        if (bytes>data.size()) return false;

        levels[mip]={data.data(),pitch,0};
        data=data.subspan(bytes);
      }

      D3D11_TEXTURE2D_DESC desc{w,h,mips,1,DXGI_FORMAT(format),{1,0},D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
      ComPtr<ID3D11Texture2D> tex;
      const bool distance=view==std::addressof(roadDistance);
      if(distance && pungun_atlas::measuring)pungun_atlas::usage(dev,"before-road");

      if(distance && pungun_atlas::directRoad(dev,desc,levels[0].pSysMem,directRoads)){
        if(pungun_atlas::measuring)pungun_atlas::usage(dev,"after-road-direct");
        continue;
      }

      if (FAILED(dev->CreateTexture2D(&desc,levels.data(),&tex))) return false;
      if (FAILED(dev->CreateShaderResourceView(tex.Get(),nullptr,view->GetAddressOf()))) return false;

      if(distance && pungun_atlas::measuring)pungun_atlas::usage(dev,"after-road-original");
    }

    // 화면의 격자(tools/wind-travel/roads.py): 지도 한 칸마다 격자, 윤곽 밖 거리, 땅 높이.
    constexpr UINT side=600;
    map_view_detail::MappedFile squares((dir/L"roads.grid").c_str());
    if (!data.empty() || squares.size!=side*side*4) return false;

    const D3D11_SUBRESOURCE_DATA level{squares.data,side*4};
    const D3D11_TEXTURE2D_DESC desc{side,side,1,1,DXGI_FORMAT_R8G8B8A8_UNORM,{1,0},D3D11_USAGE_IMMUTABLE,
        D3D11_BIND_SHADER_RESOURCE};
    ComPtr<ID3D11Texture2D> tex;

    return SUCCEEDED(dev->CreateTexture2D(&desc,&level,&tex)) &&
        SUCCEEDED(dev->CreateShaderResourceView(tex.Get(),nullptr,&roadGrid));
  }

  // 수풀 자료는 압축 전 RGBA 첫 밉을 기준으로 만든다. BC7은 판 5에 함께 기록한 원본 지문으로 대조한다.
  struct FoliageSource {
    std::span<const std::byte> rgba;
    std::uint64_t original_hash{};

    std::uint64_t hash() const {
      if (rgba.empty()) return original_hash;

      std::uint64_t value=14695981039346656037ull;
      for (auto b:rgba) value=(value^std::to_integer<unsigned char>(b))*1099511628211ull;
      return value;
    }
  };

  static bool loadFoliage(Device* dev,const std::filesystem::path& dir,
                          std::span<const std::byte> materials,
                          std::span<const FoliageSource> bases,
                          std::vector<ComPtr<SRV>>& resolved) {
    map_view_detail::MappedFile file((dir/L"foliage.materials").c_str());
    if (file.size<20) return false;

    const bool bc7=!std::memcmp(file.data,"S8LEAF02",8);
    if (!bc7 && std::memcmp(file.data,"S8LEAF01",8)) return false;

    std::span<const std::byte> data(file.data+8,size_t(file.size-8));
    auto take=[&](size_t n)->const std::byte* {
      if (n>data.size()) return nullptr;

      auto start=data.data();
      data=data.subspan(n);
      return start;
    };

    auto read=[&](auto& value) {
      auto p=take(sizeof value);
      if (p) std::memcpy(&value,p,sizeof value);
      return p!=nullptr;
    };

    UINT counts[3]{};
    if (!read(counts) || counts[0]!=resolved.size() || counts[1]>bases.size() || counts[2]>resolved.size())
        return false;

    auto table=take(materials.size());
    if (!table || std::memcmp(table,materials.data(),materials.size())) return false;

    auto indices=take(resolved.size()*sizeof(UINT));
    if (!indices) return false;

    for (UINT i=0;i<counts[1];++i) {
      UINT index{};
      std::uint64_t expected{};
      if (!read(index) || index>=bases.size() || !read(expected)) return false;
      if (expected!=bases[index].hash()) return false;
    }

    std::vector<ComPtr<SRV>> variants(counts[2]);
    for (auto& variant:variants) {
      UINT shape[3]{};
      if (!read(shape)) return false;

      const auto [w,h,mips]=shape;
      if (!w || !h || w>16384 || h>16384 || !mips || mips>15) return false;

      std::array<D3D11_SUBRESOURCE_DATA,15> levels{};
      for (UINT mip=0;mip<mips;++mip) {
        auto& level=levels[mip];
        const UINT width=(std::max)(1u,w>>mip), height=(std::max)(1u,h>>mip);
        level.SysMemPitch=bc7 ? ((width+3)/4)*16 : width*4;
        level.pSysMem=take(size_t(level.SysMemPitch)*(bc7 ? (height+3)/4 : height));
        if (!level.pSysMem) return false;
      }

      const auto format=bc7 ? DXGI_FORMAT_BC7_UNORM_SRGB : DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
      D3D11_TEXTURE2D_DESC desc{w,h,mips,1,format,{1,0},D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
      ComPtr<ID3D11Texture2D> tex;
      if (FAILED(dev->CreateTexture2D(&desc,levels.data(),&tex)) ||
          FAILED(dev->CreateShaderResourceView(tex.Get(),nullptr,&variant))) return false;
    }

    for (size_t i=0;i<resolved.size();++i) {
      UINT index{};
      std::memcpy(&index,indices+i*sizeof index,sizeof index);
      if (index==UINT_MAX) continue;
      if (index>=variants.size()) return false;

      resolved[i]=variants[index];
    }

    return data.empty();
  }

  bool ultra{};
  bool reflectionsEnabled=true;

  bool loadShore(Device* dev,const std::int8_t* field,UINT side,const void* kinds,UINT kindSide) {
    const auto texture=[&](const void* bytes,UINT size,UINT texel,DXGI_FORMAT format,ComPtr<SRV>& view) {
      const D3D11_TEXTURE2D_DESC desc{size,size,1,1,format,{1,0},D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
      const D3D11_SUBRESOURCE_DATA data{bytes,size*texel};
      ComPtr<ID3D11Texture2D> tex;

      return SUCCEEDED(dev->CreateTexture2D(&desc,&data,&tex)) &&
             SUCCEEDED(dev->CreateShaderResourceView(tex.Get(),nullptr,view.ReleaseAndGetAddressOf()));
    };

    return texture(field,side,1,DXGI_FORMAT_R8_SNORM,shoreField) &&
           texture(kinds,kindSide,2,DXGI_FORMAT_R8G8_UNORM,waterKinds);
  }

  UINT renderWidth=1920, renderHeight=1080;

  bool surface(Device* dev, Surface& s, DXGI_FORMAT format, UINT layers=1,
                      UINT width=0, UINT height=0, bool mipmaps=false) {
    D3D11_TEXTURE2D_DESC d{};
    d.Width=width?width:renderWidth;
    d.Height=height?height:renderHeight;
    d.MipLevels=mipmaps?0:1;
    d.ArraySize=layers;
    d.Format=format;
    d.SampleDesc.Count=1;
    d.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
    if (mipmaps) d.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;

    ComPtr<ID3D11Texture2D> tex;
    if (FAILED(dev->CreateTexture2D(&d,nullptr,&tex)) ||
        FAILED(dev->CreateShaderResourceView(tex.Get(),nullptr,&s.read))) return false;

    for (UINT i=0;i<layers;++i) {
      D3D11_RENDER_TARGET_VIEW_DESC v{};
      v.Format=format;
      if (layers>1) {
        v.ViewDimension=D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
        v.Texture2DArray.FirstArraySlice=i;
        v.Texture2DArray.ArraySize=1;
      } else v.ViewDimension=D3D11_RTV_DIMENSION_TEXTURE2D;

      if (FAILED(dev->CreateRenderTargetView(tex.Get(),&v,&s.write[i]))) return false;
    }

    return true;
  }

  static bool compressed(Device* dev, ComPtr<SRV>& srv, std::span<const std::byte> data,
                         DXGI_FORMAT format, UINT width, UINT depth, UINT mips, bool cube=false, UINT height=0,
                         UINT layers=1) {
    if(!height)height=width;
    const UINT block =
        format==DXGI_FORMAT_BC4_UNORM || format==DXGI_FORMAT_BC1_UNORM || format==DXGI_FORMAT_BC1_UNORM_SRGB ? 8:16;
    std::vector<D3D11_SUBRESOURCE_DATA> levels;
    if(cube)layers=6;

    for (UINT face=0;face<layers;++face) for (UINT m=0;m<mips;++m) {
      UINT w=(std::max)(1u,width>>m), z=(std::max)(1u,depth>>m);
      UINT pitch=((w+3)/4)*block, slice=pitch*(((std::max)(1u,height>>m)+3)/4);
      size_t bytes=size_t(slice)*z;
      if (bytes>data.size()) return false;

      levels.push_back({data.data(),pitch,slice});
      data=data.subspan(bytes);
    }

    if (!data.empty()) return false;

    if (depth>1) {
      D3D11_TEXTURE3D_DESC d{width,width,depth,mips,format,D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
      ComPtr<ID3D11Texture3D> t;
      return SUCCEEDED(dev->CreateTexture3D(&d,levels.data(),&t)) &&
             SUCCEEDED(dev->CreateShaderResourceView(t.Get(),nullptr,&srv));
    }

    D3D11_TEXTURE2D_DESC d{width,height,mips,layers,format,{1,0},D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
    if (cube) d.MiscFlags=D3D11_RESOURCE_MISC_TEXTURECUBE;
    ComPtr<ID3D11Texture2D> t;

    return SUCCEEDED(dev->CreateTexture2D(&d,levels.data(),&t)) &&
           SUCCEEDED(dev->CreateShaderResourceView(t.Get(),nullptr,&srv));
  }

  // 자료 묶음을 다시 받지 않도록 바뀐 셰이더는 풍운 묶음의 map-shaders 에 둔다. 없으면 자료 묶음의 것을 쓴다.
  static std::filesystem::path shaderFile(const std::filesystem::path& dir,const wchar_t* name) {
    auto path=dir.parent_path()/L"map-shaders"/name;
    std::error_code error;
    return std::filesystem::exists(path,error)?path:dir/name;
  }

  bool load(Device* dev, const std::filesystem::path& dir) {
    if(ultra) {
      // Bake-Terrain.ps1에서 만든 고정 규격의 DX10 배열. 머리말 다음에 색 12장과 법선 12장이 이어진다.
      map_view_detail::MappedFile terrain((dir.parent_path()/L"assets"/L"terrain.dds").c_str());
      std::array<uint32_t,37> header{};
      if(terrain.size>=sizeof(header)) std::memcpy(header.data(),terrain.data,sizeof(header));
      if(header[0]!=0x20534444 || header[3]!=512 || header[4]!=512 || header[7]!=10 ||
         header[21]!=0x30315844 || header[32]!=DXGI_FORMAT_BC7_UNORM ||
         header[33]!=D3D11_RESOURCE_DIMENSION_TEXTURE2D || header[35]!=24 ||
         !compressed(dev,terrainMaterials,{terrain.data+sizeof(header),size_t(terrain.size-sizeof(header))},
                     DXGI_FORMAT_BC7_UNORM,512,1,10,false,512,24))
        log_background(L"전국도 사계절 지형 재질 적재 실패 · 기본 지형 사용");
    }

    if (!loadRoads(dev,dir)) return false;

    map_view_detail::MappedFile file((dir/L"battle.environment").c_str());
    if (file.size<8 || std::memcmp(file.data,"S8ENV004",8)) return false;

    std::span<const std::byte> bytes(file.data+8,size_t(file.size-8));
    std::array<std::span<const std::byte>,33> blocks;

    for (auto& b:blocks) {
      if (bytes.size()<4) return false;

      UINT n{};
      std::memcpy(&n,bytes.data(),4);
      bytes=bytes.subspan(4);
      if (!n || n>bytes.size()) return false;

      b=bytes.first(n);
      bytes=bytes.subspan(n);
    }

    if (!bytes.empty() || blocks[4].size()!=sizeof riverValues || blocks[5].size()!=sizeof lightValues) return false;
    if (blocks[23].size()!=432 || blocks[26].size()!=8) return false;

    std::memcpy(&sceneExposure,blocks[26].data(),sizeof sceneExposure);
    if (!std::isfinite(sceneExposure) || sceneExposure<=0) return false;

    D3D11_BUFFER_DESC postDesc{432,D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER};
    std::array<float,108> post{};
    std::memcpy(post.data(),blocks[23].data(),sizeof post);
    post[0]=float(renderWidth);
    post[1]=float(renderHeight);
    post[2]=1.f/renderWidth;
    post[3]=1.f/renderHeight;

    D3D11_SUBRESOURCE_DATA postData{post.data()};
    D3D11_TEXTURE2D_DESC scaleDesc{2,1,1,1,DXGI_FORMAT_R32_FLOAT,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_SHADER_RESOURCE};
    D3D11_SUBRESOURCE_DATA scaleData{blocks[26].data(),8};
    if (FAILED(dev->CreateBuffer(&postDesc,&postData,&postCB)) ||
        FAILED(dev->CreateTexture2D(&scaleDesc,&scaleData,&exposureTexture)) ||
        FAILED(dev->CreateShaderResourceView(exposureTexture.Get(),nullptr,&exposureInfo)) ||
        FAILED(dev->CreateVertexShader(blocks[20].data(),blocks[20].size(),nullptr,&postVertex)) ||
        FAILED(dev->CreatePixelShader(blocks[21].data(),blocks[21].size(),nullptr,&grade)) ||
        FAILED(dev->CreatePixelShader(blocks[22].data(),blocks[22].size(),nullptr,&antialias))) return false;

    auto lut=[&](size_t index, DXGI_FORMAT format, UINT texel, ComPtr<SRV>& view) {
      constexpr UINT edge=32;
      if (blocks[index].size()!=edge*edge*edge*texel) return false;

      D3D11_TEXTURE3D_DESC d{edge,edge,edge,1,format,D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
      D3D11_SUBRESOURCE_DATA data{blocks[index].data(),edge*texel,edge*edge*texel};
      ComPtr<ID3D11Texture3D> tex;

      return SUCCEEDED(dev->CreateTexture3D(&d,&data,&tex)) &&
          SUCCEEDED(dev->CreateShaderResourceView(tex.Get(),nullptr,&view));
    };

    if (!lut(24,DXGI_FORMAT_R16G16B16A16_FLOAT,8,hdrLut) ||
        !lut(25,DXGI_FORMAT_B8G8R8A8_UNORM,4,dramaticLut)) return false;
    if (blocks[27].size()!=1184 || blocks[29].size()!=64*8 || blocks[31].size()!=320 ||
        blocks[32].size()!=256*256*4) return false;

    std::memcpy(reflectionValues.data(),blocks[31].data(),sizeof reflectionValues);
    std::fill_n(reflectionValues.data()+44,20,0.f);
    reflectionValues[47]=reflectionValues[63]=1.f;

    auto fixedBuffer=[&](UINT size,const void* bytes,ComPtr<ID3D11Buffer>& out) {
      D3D11_BUFFER_DESC desc{size,D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER};
      D3D11_SUBRESOURCE_DATA initial{bytes};
      return SUCCEEDED(dev->CreateBuffer(&desc,&initial,&out));
    };

    D3D11_TEXTURE3D_DESC optics{1,1,64,1,DXGI_FORMAT_R16G16B16A16_FLOAT,D3D11_USAGE_IMMUTABLE,
        D3D11_BIND_SHADER_RESOURCE};
    D3D11_SUBRESOURCE_DATA opticalData{blocks[29].data(),8,8};
    ComPtr<ID3D11Texture3D> opticalTex;
    D3D11_TEXTURE2D_DESC brdfDesc{256,256,1,1,DXGI_FORMAT_R16G16_FLOAT,{1,0},D3D11_USAGE_IMMUTABLE,
        D3D11_BIND_SHADER_RESOURCE};
    D3D11_SUBRESOURCE_DATA brdfData{blocks[32].data(),256*4};
    ComPtr<ID3D11Texture2D> brdfTex;
    if (!fixedBuffer(1184,blocks[27].data(),fogCB) ||
        FAILED(dev->CreateTexture3D(&optics,&opticalData,&opticalTex)) ||
        FAILED(dev->CreateShaderResourceView(opticalTex.Get(),nullptr,&opticalProfile)) ||
        FAILED(dev->CreateTexture2D(&brdfDesc,&brdfData,&brdfTex)) ||
        FAILED(dev->CreateShaderResourceView(brdfTex.Get(),nullptr,&brdf)) ||
        FAILED(dev->CreatePixelShader(blocks[30].data(),blocks[30].size(),nullptr,&reflections)) ||
        !compressed(dev,fogMask,blocks[28],DXGI_FORMAT_BC1_UNORM_SRGB,512,1,1)) return false;

    std::memcpy(riverValues.data(),blocks[4].data(),sizeof riverValues);
    std::memcpy(lightValues.data(),blocks[5].data(),sizeof lightValues);
    if(blocks[15].size()!=sizeof leafValues || blocks[16].size()!=sizeof leafLightValues)return false;

    std::memcpy(leafValues.data(),blocks[15].data(),sizeof leafValues);
    std::memcpy(leafLightValues.data(),blocks[16].data(),sizeof leafLightValues);
    if(FAILED(dev->CreatePixelShader(blocks[13].data(),blocks[13].size(),nullptr,&leaf)) ||
       FAILED(dev->CreatePixelShader(blocks[14].data(),blocks[14].size(),nullptr,&leafLight)))return false;

    for(size_t i=0;i<leafDefaults.size();++i) {
      const bool scalar=i==1;
      if(blocks[17+i].size()!=(scalar?4:16))return false;

      D3D11_TEXTURE2D_DESC d{1,1,1,1,scalar?DXGI_FORMAT_R32_FLOAT:DXGI_FORMAT_R32G32B32A32_FLOAT,{1,0},
                             D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
      D3D11_SUBRESOURCE_DATA data{blocks[17+i].data(),scalar?4u:16u};
      ComPtr<ID3D11Texture2D> tex;
      if(FAILED(dev->CreateTexture2D(&d,&data,&tex))||
          FAILED(dev->CreateShaderResourceView(tex.Get(),nullptr,&leafDefaults[i])))return false;
    }

    if (FAILED(dev->CreatePixelShader(blocks[0].data(),blocks[0].size(),nullptr,&river)) ||
        FAILED(dev->CreatePixelShader(blocks[1].data(),blocks[1].size(),nullptr,&light)) ||
        FAILED(dev->CreateVertexShader(blocks[2].data(),blocks[2].size(),nullptr,&screenVertex)) ||
        FAILED(dev->CreatePixelShader(cityCloud,sizeof cityCloud,nullptr,&cloud))) return false;

    auto vs=[&](const wchar_t* name,ComPtr<ID3D11VertexShader>& shader) {
      map_view_detail::MappedFile f(shaderFile(dir,name).c_str());
      return f.size && SUCCEEDED(dev->CreateVertexShader(f.data,f.size,nullptr,&shader));
    };

    auto ps=[&](const wchar_t* name,ComPtr<ID3D11PixelShader>& shader) {
      map_view_detail::MappedFile f(shaderFile(dir,name).c_str());
      return f.size && SUCCEEDED(dev->CreatePixelShader(f.data,f.size,nullptr,&shader));
    };

    if (!vs(L"river.cso",riverVertex)||!vs(L"coast.cso",coastVertex)||!vs(L"cloud.cso",cloudVertex)||
        !vs(L"foliage.cso",leafVertex)||
        FAILED(dev->CreatePixelShader(cityLeavesResolve,sizeof(cityLeavesResolve),nullptr,&leafResolve))||
        !(ultra ? ps(directRoads?L"riverAtlas.cso":L"riverPaint.cso",composite) :
          directRoads?pungun_atlas::pixelShader(dev,"map-battle.cso",composite):ps(L"composite.cso",composite))||
          !ps(L"sceneRadiance.cso",radiance)||
          FAILED(dev->CreatePixelShader(cityAerial,sizeof cityAerial,nullptr,&aerial))||
        !ps(L"opaqueReciprocalDepth.cso",encodeDepth) || !ps(L"postDepth.cso",encodePostDepth) ||
        !ps(L"downsampleRadiance.cso",downsample) ||
        FAILED(dev->CreatePixelShader(ultra?cityContact:cityFog,ultra?sizeof(cityContact):sizeof(cityFog),nullptr,
          &fog)) || !ps(L"screenReflection.cso",traceReflection) ||
        !ps(L"waterPostDepth.cso",encodeWaterDepth)) return false;

    if(ultra) {
      if(FAILED(dev->CreateGeometryShader(seasonGrass,sizeof(seasonGrass),nullptr,&grassPatch)) ||
         !ps(L"grassColor.cso",grassColor))return false;
      ps(L"shoreCut.cso",shoreCut); // 예전 풍운에는 없다. 그때는 원래 물가로 그린다.
    }

    map_view_detail::MappedFile gs((dir/L"leafTangents.cso").c_str());
    if(!gs.size||FAILED(dev->CreateGeometryShader(gs.data,gs.size,nullptr,&leafTangents)))return false;

    auto cb=[&](UINT n,ComPtr<ID3D11Buffer>& buffer){
      D3D11_BUFFER_DESC d{n,D3D11_USAGE_DYNAMIC,D3D11_BIND_CONSTANT_BUFFER,D3D11_CPU_ACCESS_WRITE};
      return SUCCEEDED(dev->CreateBuffer(&d,nullptr,&buffer));
    };

    D3D11_SAMPLER_DESC sampler{};
    sampler.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.MaxLOD=D3D11_FLOAT32_MAX;
    sampler.AddressU=sampler.AddressV=sampler.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.ComparisonFunc=D3D11_COMPARISON_NEVER;

    auto point=sampler;
    point.Filter=D3D11_FILTER_MIN_MAG_MIP_POINT;
    if (FAILED(dev->CreateSamplerState(&point,&pointClamp))) return false;

    D3D11_BLEND_DESC blend{};
    auto& rt=blend.RenderTarget[0];
    rt.BlendEnable=TRUE;
    rt.SrcBlend=D3D11_BLEND_SRC_ALPHA;
    rt.DestBlend=D3D11_BLEND_INV_SRC_ALPHA;
    rt.SrcBlendAlpha=D3D11_BLEND_ONE;
    rt.DestBlendAlpha=D3D11_BLEND_ZERO;
    rt.BlendOp=rt.BlendOpAlpha=D3D11_BLEND_OP_ADD;
    rt.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_RED|D3D11_COLOR_WRITE_ENABLE_GREEN|D3D11_COLOR_WRITE_ENABLE_BLUE;

    auto add=blend;
    add.RenderTarget[0].SrcBlend=add.RenderTarget[0].DestBlend=D3D11_BLEND_ONE;
    if (FAILED(dev->CreateBlendState(&add,&additive))) return false;

    return SUCCEEDED(dev->CreateBlendState(&blend,&aerialBlend)) &&
        SUCCEEDED(dev->CreateSamplerState(&sampler,&clampSampler)) &&
      cb(sizeof riverValues,riverCB) && cb(sizeof lightValues,lightCB) && cb(80,resolveCB) &&
      cb(sizeof reflectionValues,reflectionCB) && cb(sizeof leafValues,leafCB) && cb(sizeof leafValues,cityLeafCB) &&
      cb(sizeof leafLightValues,leafLightCB) &&
      compressed(dev,textures[0],blocks[6],DXGI_FORMAT_BC5_UNORM,512,128,8) &&
      compressed(dev,textures[1],blocks[7],DXGI_FORMAT_BC4_UNORM,1024,1,9) &&
      compressed(dev,textures[2],blocks[8],DXGI_FORMAT_BC6H_UF16,256,1,6,true) &&
      compressed(dev,textures[3],blocks[9],DXGI_FORMAT_BC7_UNORM,128,128,6) &&
      compressed(dev,textures[4],blocks[10],DXGI_FORMAT_BC7_UNORM,32,32,4) &&
      compressed(dev,textures[5],blocks[11],DXGI_FORMAT_BC7_UNORM,128,1,6) &&
      compressed(dev,textures[6],blocks[12],DXGI_FORMAT_BC1_UNORM,2048,1,1) &&
      surface(dev,albedo,DXGI_FORMAT_B8G8R8A8_UNORM_SRGB) &&
      surface(dev,normal,DXGI_FORMAT_R16G16B16A16_UNORM) &&
      // 수풀·물 조명과 반사가 읽는 마지막 층은 재질 3번, 발광 1번이다.
      surface(dev,material,DXGI_FORMAT_B8G8R8A8_UNORM,4) &&
      surface(dev,emission,DXGI_FORMAT_R11G11B10_FLOAT,2) &&
      surface(dev,illumination,DXGI_FORMAT_R16G16B16A16_FLOAT) &&
      surface(dev,hdrScene,DXGI_FORMAT_R11G11B10_FLOAT) &&
      surface(dev,atmosphereScene,DXGI_FORMAT_R11G11B10_FLOAT) &&
      (!reflectionsEnabled ||
       (surface(dev,screenHits,DXGI_FORMAT_R16G16B16A16_FLOAT,1,(renderWidth+1)/2,(renderHeight+1)/2,true) &&
        surface(dev,hitDistance,DXGI_FORMAT_R8_UNORM,1,(renderWidth+1)/2,(renderHeight+1)/2))) &&
      surface(dev,transmission,DXGI_FORMAT_R16G16B16A16_FLOAT,1,(renderWidth+1)/2,(renderHeight+1)/2,true) &&
      surface(dev,cloudMap,DXGI_FORMAT_R8_UNORM,1,512,512) && surface(dev,opaqueDepth,DXGI_FORMAT_R32_FLOAT);
  }

  static bool upload(Context* ctx,ID3D11Buffer* b,const void* src,UINT n) {
    D3D11_MAPPED_SUBRESOURCE m{};
    if (FAILED(ctx->Map(b,0,D3D11_MAP_WRITE_DISCARD,0,&m))) return false;

    std::memcpy(m.pData,src,n);
    ctx->Unmap(b,0);
    return true;
  }

  bool update(Context* ctx,const float* camera,UINT season,UINT weather=0,const float* city=nullptr) {
    using namespace DirectX;
    XMFLOAT4X4 vp;
    std::memcpy(&vp,camera,sizeof vp);

    // Campaign Z is up. Convert to the battle's Y-up units before lighting reconstruction.
    auto matrix=XMLoadFloat4x4(&vp);
    auto inv=XMMatrixInverse(nullptr,matrix);
    auto toBattle=XMMatrixSet(1/.0034f,0,0,0, 0,0,1/.0034f,0, 0,1/.0034f,0,0, 0,0,0,1);

    // 사전 적재한 전장 원본은 다음 외출의 기본값으로 남겨 둔다.
    auto l=lightValues;
    auto fl=leafLightValues;
    if (city && city[3]) {
      for (auto* target : {l.data(),fl.data()}) {
        for (int i=0;i<2;++i) {
          std::copy_n(city+4*i,3,target+4*i);
          std::copy_n(city+8+4*i,3,target+16+4*i);
        }

        std::copy_n(city+16,3,target+36);
        constexpr int count=2;
        std::memcpy(target+40,&count,sizeof count);
      }
    }

    XMFLOAT4X4 nativeInverse;
    XMStoreFloat4x4(&nativeInverse,XMMatrixTranspose(toBattle*inv));
    std::memcpy(l.data()+108,&nativeInverse,sizeof nativeInverse);
    XMVECTOR eye=XMVector4Transform(XMVectorSet(0,0,0,1),XMMatrixTranspose(toBattle*inv));
    XMFLOAT4 pos;
    XMStoreFloat4(&pos,eye);
    l[44]=l[64]=pos.x;
    l[45]=l[65]=pos.y;
    l[46]=l[66]=pos.z;

    // View axes (right, up, toward the eye) in battle coordinates, also used in the G-buffer normal encoding.
    float basis[12]{};
    for (int i=0;i<3;++i) {
      const float* row=camera+i*4;
      const float scale=(i==2?-1.f:1.f)/std::hypot(row[0],row[1],row[2]);
      basis[i*4]=row[0]*scale;
      basis[i*4+1]=row[2]*scale;
      basis[i*4+2]=row[1]*scale;
    }

    std::copy_n(basis,12,riverValues.data()+4);
    std::copy_n(basis,12,l.data()+92);
    std::copy_n(basis,12,leafValues.data()+4);

    std::copy_n(basis,12,fl.data()+80);
    std::memcpy(fl.data()+96,&nativeInverse,sizeof nativeInverse);
    fl[44]=pos.x;
    fl[45]=pos.y;
    fl[46]=pos.z;
    for (int i=0;i<3;++i) l[68+i]=-basis[8+i];

    // The reflection merge only uses reconstructed positions for the eye vector.
    // Parallel travel view rays have a constant surface-to-eye direction.
    std::copy_n(basis+8,3,reflectionValues.data()+8);
    std::copy_n(basis,12,reflectionValues.data()+32);

    // Native refraction projects a world-space ray back into the opaque screen.
    // Both screen UV and reciprocal opaque depth must describe this camera.
    XMFLOAT4X4 worldToClip;
    XMStoreFloat4x4(&worldToClip,matrix*XMMatrixInverse(nullptr,toBattle));

    for (int col=0;col<4;++col) {
      l[76+col]=.5f*(worldToClip.m[3][col]+worldToClip.m[0][col]);
      l[80+col]=.5f*(worldToClip.m[3][col]-worldToClip.m[1][col]);
      l[84+col]=worldToClip.m[3][col];
    }

    l[72]=0;
    l[73]=1;
    l[88]=l[89]=0;
    l[90]=l[91]=1;
    riverValues[26]=std::fmod(camera[23]*.12f,1.f);

    float resolve[20]{};
    XMFLOAT4X4 inverse;
    XMStoreFloat4x4(&inverse,inv);
    std::memcpy(resolve,&inverse,sizeof inverse);// 전장 구름의 빛 투과량과 외출 지도 광량을 함께 조정한다.
    constexpr float shade[]{1.f,.78f,.84f,.59f,.88f};
    const float lightRatio=shade[weather];
    resolve[16]=sceneExposure/lightRatio;

    // 맑음과 흐림은 장면 합성이 끝난 뒤 색상표에 들어가는 노출만 높인다.
    const bool dry=weather==0 || weather==1;
    if (dry!=dryExposure) {
      const float value=sceneExposure*(dry ? 1.3f : 1.f);
      const float scales[]{value,1.f/value};
      ctx->UpdateSubresource(exposureTexture.Get(),0,nullptr,scales,sizeof scales,0);
      dryExposure=dry;
    }

    resolve[17]=camera[23];
    resolve[18]=static_cast<float>(season);
    resolve[19]=city ? city[19] : 0.f;
    auto cityLeaf = leafValues;
    cityLeaf[16] = .3494118f; // 낙양의 나무 세 재질에 쓰이는 잘라내기 기준

    return upload(ctx,cityLeafCB.Get(),cityLeaf.data(),sizeof cityLeaf) &&
      upload(ctx,leafCB.Get(),leafValues.data(),sizeof leafValues) &&
      upload(ctx,reflectionCB.Get(),reflectionValues.data(),sizeof reflectionValues) &&
      upload(ctx,leafLightCB.Get(),fl.data(),sizeof fl) &&
      upload(ctx,riverCB.Get(),riverValues.data(),sizeof riverValues) &&
      upload(ctx,lightCB.Get(),l.data(),sizeof lightValues) &&
      upload(ctx,resolveCB.Get(),resolve,sizeof resolve);
  }

  static void viewport(Context* ctx,UINT w,UINT h) {
    D3D11_VIEWPORT v{0,0,float(w),float(h),0,1};
    ctx->RSSetViewports(1,&v);
  }

  static void unbind(Context* ctx) {
    SRV* empty[13]{};
    ctx->PSSetShaderResources(0,13,empty);
    ctx->OMSetRenderTargets(0,nullptr,nullptr);
  }

  void renderCloud(Context* ctx,ID3D11SamplerState* wrap) {
    viewport(ctx,512,512);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(cloudVertex.Get(),nullptr,0);
    ctx->PSSetShader(cloud.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());

    ID3D11SamplerState* ss[]{wrap,wrap,wrap,wrap};
    ctx->PSSetSamplers(0,4,ss);
    SRV* in[]{textures[3].Get(),textures[4].Get(),textures[5].Get(),textures[6].Get()};
    ctx->PSSetShaderResources(0,4,in);
    ctx->OMSetRenderTargets(1,cloudMap.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
  }

  void beginLeaves(Context* ctx,ID3D11DepthStencilView* depth,ID3D11SamplerState* wrap) {
    unbind(ctx);
    const float zero[4]{};
    ctx->ClearRenderTargetView(albedo.write[0].Get(),zero);
    RTV* rt[]{albedo.write[0].Get(),normal.write[0].Get(),material.write[0].Get(),emission.write[0].Get(),
        material.write[2].Get()};
    ctx->OMSetRenderTargets(5,rt,depth);
    ctx->VSSetShader(leafVertex.Get(),nullptr,0);
    ctx->PSSetShader(leaf.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,leafCB.GetAddressOf());

    ID3D11SamplerState* ss[]{wrap,wrap,wrap,wrap};
    ctx->PSSetSamplers(0,4,ss);
  }

  void leafMaterial(Context* ctx,SRV* base,SRV* normalAtlas) {
    SRV* views[]{base,leafDefaults[0].Get(),leafDefaults[1].Get(),normalAtlas?normalAtlas:leafDefaults[2].Get()};
    ctx->PSSetShaderResources(0,4,views);
    ctx->GSSetShader(normalAtlas?leafTangents.Get():nullptr,nullptr,0);
  }

  void finishLeaves(Context* ctx,RTV* scene,SRV* depth,ID3D11SamplerState* wrap,ID3D11Buffer* camera) {
    unbind(ctx);
    ctx->GSSetShader(nullptr,nullptr,0);
    ctx->VSSetShader(screenVertex.Get(),nullptr,0);
    ctx->PSSetShader(leafLight.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,leafLightCB.GetAddressOf());

    SRV* src[]{nullptr,nullptr,textures[2].Get(),depth,albedo.read.Get(),material.read.Get(),normal.read.Get(),
        emission.read.Get()};
    ctx->PSSetShaderResources(0,8,src);
    ctx->OMSetRenderTargets(1,illumination.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->PSSetShader(leafResolve.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,&camera);
    ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());

    SRV* result[]{illumination.read.Get(),albedo.read.Get(),nullptr,nullptr,cloudMap.read.Get(),depth};
    ctx->PSSetShaderResources(0,6,result);
    ctx->PSSetSamplers(0,1,&wrap);
    ctx->OMSetRenderTargets(1,&scene,nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
  }

  void beginHdr(Context* ctx) {
    unbind(ctx);
    ctx->VSSetShader(screenVertex.Get(),nullptr,0);
    ctx->PSSetShader(radiance.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());
    ctx->PSSetShaderResources(0,1,atmosphereScene.read.GetAddressOf());
    ctx->OMSetRenderTargets(1,hdrScene.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
  }

  void beginRiver(Context* ctx,ID3D11DepthStencilView* depth,SRV* depthRead,ID3D11Buffer* camera,
      ID3D11SamplerState* wrap) {
    unbind(ctx);
    viewport(ctx,(renderWidth+1)/2,(renderHeight+1)/2);
    ctx->VSSetShader(screenVertex.Get(),nullptr,0);
    ctx->PSSetShader(downsample.Get(),nullptr,0);
    ctx->PSSetSamplers(0,1,clampSampler.GetAddressOf());
    ctx->PSSetShaderResources(0,1,hdrScene.read.GetAddressOf());
    ctx->OMSetRenderTargets(1,transmission.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->GenerateMips(transmission.read.Get());
    viewport(ctx,renderWidth,renderHeight);
    ctx->PSSetShader(encodeDepth.Get(),nullptr,0);
    ctx->PSSetShaderResources(5,1,&depthRead);
    ctx->OMSetRenderTargets(1,opaqueDepth.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);

    const float zero[4]{};
    ctx->ClearRenderTargetView(albedo.write[0].Get(),zero);
    RTV* rt[]{albedo.write[0].Get(),normal.write[0].Get(),material.write[0].Get(),emission.write[0].Get(),
              material.write[2].Get(),emission.write[1].Get()};
    ctx->OMSetRenderTargets(6,rt,depth);
    ctx->VSSetShader(riverVertex.Get(),nullptr,0);
    ctx->VSSetConstantBuffers(0,1,&camera);
    ctx->PSSetShader(river.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,riverCB.GetAddressOf());

    SRV* waves[]{textures[0].Get(),textures[1].Get()};
    ctx->PSSetShaderResources(0,2,waves);
    ID3D11SamplerState* ss[]{wrap,wrap};
    ctx->PSSetSamplers(0,2,ss);
  }

  void finishRiver(Context* ctx,RTV* scene,SRV* depth,SRV* roads,ID3D11SamplerState* wrap,SRV* groundColor,
      SRV* waterColor) {
    unbind(ctx);
    ctx->VSSetShader(screenVertex.Get(),nullptr,0);
    if(shoreField) {
      // 윤곽 밖의 수면을 지워 조명·반사·합성이 모두 같은 물가를 쓰게 한다.
      RTV* rt[]{albedo.write[0].Get(),normal.write[0].Get(),material.write[0].Get(),emission.write[0].Get(),
                material.write[2].Get(),emission.write[1].Get()};
      ctx->OMSetRenderTargets(6,rt,nullptr);
      ctx->PSSetShader(shoreCut.Get(),nullptr,0);
      ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());
      ctx->PSSetShaderResources(5,1,&depth);
      ctx->PSSetShaderResources(13,1,shoreField.GetAddressOf());
      ctx->PSSetSamplers(1,1,clampSampler.GetAddressOf());
      ctx->Draw(3,0);
      unbind(ctx);
    }

    ctx->PSSetShader(light.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,lightCB.GetAddressOf());
    SRV* src[]{opaqueDepth.read.Get(),nullptr,textures[2].Get(),transmission.read.Get(),depth,albedo.read.Get(),
               material.read.Get(),normal.read.Get(),emission.read.Get()};
    ctx->PSSetShaderResources(0,9,src);

    ID3D11SamplerState* ss[]{clampSampler.Get(),clampSampler.Get(),clampSampler.Get(),clampSampler.Get()};
    ctx->PSSetSamplers(0,4,ss);
    ctx->OMSetRenderTargets(1,illumination.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->PSSetShader(composite.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());
    if(directRoads)ctx->PSSetShaderResources(10,1,directRoads.GetAddressOf());

    SRV* finalViews[]{illumination.read.Get(),albedo.read.Get(),nullptr,roads,cloudMap.read.Get(),depth};
    if(ultra) {
      finalViews[2]=normal.read.Get();
      SRV* layers[]{transmission.read.Get(),waterColor,directRoads.Get(),groundColor,opaqueDepth.read.Get()};
      ctx->PSSetShaderResources(8,5,layers);
      SRV* shore[]{shoreField.Get(),waterKinds.Get()};
      ctx->PSSetShaderResources(13,2,shore);
      ctx->PSSetSamplers(1,1,clampSampler.GetAddressOf());
    }

    ctx->PSSetShaderResources(0,6,finalViews);
    ctx->PSSetSamplers(0,1,&wrap);
    ctx->OMSetRenderTargets(1,&scene,nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
  }

  void renderAerial(Context* ctx,ID3D11Buffer* camera,RTV* scene,SRV* depth,ID3D11SamplerState* wrap) {
    unbind(ctx);
    ctx->IASetInputLayout(nullptr);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(screenVertex.Get(),nullptr,0);
    ctx->PSSetShader(aerial.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,&camera);
    ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());

    SRV* input[]{depth,textures[2].Get(),roadGrid.Get()};
    ctx->PSSetShaderResources(5,3,input);
    ctx->PSSetSamplers(0,1,&wrap);
    ctx->OMSetRenderTargets(1,&scene,nullptr);
    ctx->OMSetBlendState(aerialBlend.Get(),nullptr,UINT_MAX);
    ctx->Draw(3,0);
    unbind(ctx);
  }

  void renderAtmosphere(Context* ctx,SRV* depth,ID3D11SamplerState* wrap,ID3D11Buffer* camera,bool water,
      ID3D11PixelShader* sunFog=nullptr,SRV* sunMap=nullptr) {
    unbind(ctx);
    ctx->VSSetShader(screenVertex.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(1,1,resolveCB.GetAddressOf());
    ctx->PSSetSamplers(0,1,&wrap);
    ctx->PSSetSamplers(1,1,clampSampler.GetAddressOf());
    ctx->PSSetConstantBuffers(0,1,&camera);
    ctx->PSSetShader(sunFog?sunFog:fog.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(3,1,fogCB.GetAddressOf());

    SRV* atmosphere[]{hdrScene.read.Get(),nullptr,nullptr,nullptr,cloudMap.read.Get(),depth,fogMask.Get(),
        opticalProfile.Get()};
    ctx->PSSetShaderResources(0,8,atmosphere);
    if(sunMap)ctx->PSSetShaderResources(8,1,&sunMap);
    ctx->OMSetRenderTargets(1,atmosphereScene.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    if (!water || !reflectionsEnabled) return;

    viewport(ctx,(renderWidth+1)/2,(renderHeight+1)/2);
    ctx->PSSetConstantBuffers(0,1,&camera);
    ctx->PSSetShader(traceReflection.Get(),nullptr,0);
    SRV* trace[]{transmission.read.Get(),albedo.read.Get(),normal.read.Get(),opaqueDepth.read.Get(),nullptr,depth};
    ctx->PSSetShaderResources(0,6,trace);

    RTV* hits[]{screenHits.write[0].Get(),hitDistance.write[0].Get()};
    ctx->OMSetRenderTargets(2,hits,nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->GenerateMips(screenHits.read.Get());
    viewport(ctx,renderWidth,renderHeight);
    ctx->PSSetShader(encodeWaterDepth.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(2,1,postCB.GetAddressOf());

    SRV* mask[]{nullptr,albedo.read.Get(),nullptr,nullptr,nullptr,depth};
    ctx->PSSetShaderResources(0,6,mask);
    ctx->OMSetRenderTargets(1,opaqueDepth.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->PSSetShader(reflections.Get(),nullptr,0);
    ctx->PSSetConstantBuffers(0,1,reflectionCB.GetAddressOf());

    SRV* merge[]{opticalProfile.Get(),brdf.Get(),textures[2].Get(),opaqueDepth.read.Get(),albedo.read.Get(),
                 material.read.Get(),normal.read.Get(),screenHits.read.Get(),nullptr,hitDistance.read.Get()};
    ctx->PSSetShaderResources(0,10,merge);
    ID3D11SamplerState* samplers[]{clampSampler.Get(),clampSampler.Get(),clampSampler.Get()};
    ctx->PSSetSamplers(0,3,samplers);
    ctx->PSSetSamplers(7,1,clampSampler.GetAddressOf());
    ctx->PSSetSamplers(9,1,clampSampler.GetAddressOf());
    ctx->OMSetBlendState(additive.Get(),nullptr,UINT_MAX);
    ctx->OMSetRenderTargets(1,atmosphereScene.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->OMSetBlendState(nullptr,nullptr,UINT_MAX);
  }

  void finishHdr(Context* ctx, RTV* displaySrgb, SRV* depth) {
    ctx->OMSetBlendState(nullptr,nullptr,UINT_MAX);
    ctx->PSSetConstantBuffers(2,1,postCB.GetAddressOf());
    ctx->PSSetShader(encodePostDepth.Get(),nullptr,0);
    ctx->PSSetShaderResources(5,1,&depth);
    ctx->OMSetRenderTargets(1,opaqueDepth.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    gradeScene(ctx,displaySrgb,opaqueDepth.read.Get(),atmosphereScene.read.Get());
  }

  void gradeScene(Context* ctx, RTV* displaySrgb, SRV* nativeDepth, SRV* hdr) {
    // Frame 4454 has zero flare and zero LDR LUT weight. The dramatic LUT uses view depth.
    SRV* inputs[]{hdr,nullptr,exposureInfo.Get(),hdrLut.Get(),nullptr,dramaticLut.Get()};
    ctx->PSSetConstantBuffers(2,1,postCB.GetAddressOf());
    ctx->PSSetShaderResources(0,6,inputs);
    ctx->PSSetShaderResources(11,1,&nativeDepth);

    ID3D11SamplerState* samplers[]{clampSampler.Get(),pointClamp.Get()};
    ctx->PSSetSamplers(7,2,samplers);
    ctx->VSSetShader(postVertex.Get(),nullptr,0);
    ctx->VSSetConstantBuffers(2,1,postCB.GetAddressOf());
    ctx->PSSetShader(grade.Get(),nullptr,0);

    if(!reflectionsEnabled) {
      ctx->OMSetRenderTargets(1,&displaySrgb,nullptr);
      ctx->Draw(3,0);
      unbind(ctx);

      return;
    }

    // 안개 합성에서 원래 장면을 마지막으로 읽었다. 색 보정은 합성본을 읽고 원래 장면 자리에 쓴다.
    ctx->OMSetRenderTargets(1,hdrScene.write[0].GetAddressOf(),nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
    ctx->PSSetShader(antialias.Get(),nullptr,0);
    ctx->PSSetShaderResources(0,1,hdrScene.read.GetAddressOf());
    ctx->OMSetRenderTargets(1,&displaySrgb,nullptr);
    ctx->Draw(3,0);
    unbind(ctx);
  }
};
