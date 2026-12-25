// 설치된 게임의 계통 그림 11장과 테두리·구슬 묶음. 원본 그림은 배포물에 넣지 않는다.
struct JewelArt {
  struct Texture {
    unsigned archive = 0, offset = 0;
    unsigned width = 0, height = 0;
    bool tried = false;
    ComPtr<ID3D11ShaderResourceView> view;

    ImTextureID id() const { return reinterpret_cast<ImTextureID>(view.Get()); }
  };

  static constexpr std::array<unsigned,12> keys{
    0x52e20e1c,0x80baa87b,0xae9342da,0xdc6bdd39,0x0a447798,0x381d11f7,
    0x65f5ac56,0x93ce46b5,0xc1a6e114,0x6894917e,0x966d2bdd,0xac311b9c};

  std::array<Texture,12> images{};
  bool indexed = false;

  static unsigned word(const std::vector<unsigned char> &data,size_t pos) {
    unsigned value;
    std::memcpy(&value,data.data()+pos,4);
    return value;
  }

  void index() {
    indexed = true;
    wchar_t exe[MAX_PATH];
    auto length = GetModuleFileNameW(nullptr,exe,MAX_PATH);
    if (!length || length>=MAX_PATH) return;

    const auto dir = std::filesystem::path(exe).parent_path()/L"0002";
    const auto read = [&](const wchar_t *file) {
      std::ifstream in(dir/file,std::ios::binary|std::ios::ate);
      const std::streamoff size = in.tellg();
      std::vector<unsigned char> data;
      if (size>0 && size<=64*1024*1024) {
        data.resize(static_cast<size_t>(size));
        if (!in.seekg(0).read(reinterpret_cast<char*>(data.data()),size)) data.clear();
      }

      return data;
    };

    const auto records = read(L"root.rdb"), locations = read(L"root.rdx");
    if (records.size()<32 || std::memcmp(records.data(),"_DRK0000",8)) return;

    for (size_t at=word(records,8);at+48<=records.size();) {
      const size_t size=word(records,at+8);
      if (size<48 || size>records.size()-at || word(records,at+12)) return;

      auto found=std::ranges::find(keys,word(records,at+36));
      if (found!=keys.end() && size>=61 && word(records,at+16)==13 && word(records,at+40)==0xafbec60c) {
        const size_t pos=at+size-13;
        if (records[pos]==1 && records[pos+1]==4) {
          const auto archive=word(records,pos+9)>>8;
          for (size_t i=0;i+8<=locations.size();i+=8)
            if ((word(locations,i)&65535)==archive) {
              auto &entry=images[found-keys.begin()];
              entry.archive=word(locations,i+4);
              entry.offset=word(records,pos+2);
              break;
            }
        }
      }

      at+=(size+3)&~size_t{3};
    }
  }

  const Texture &get(ID3D11Device *device,int n) {
    if (!indexed) index();
    auto &image=images[n];
    if (image.tried) return image;

    image.tried=true;
    if (!image.archive) return image;

    const auto bytes=read_archive_resource(image.archive,image.offset,nullptr,0);
    if (bytes<32 || bytes>32*1024*1024) return image;

    std::vector<unsigned char> data(static_cast<size_t>(bytes));
    if (read_archive_resource(image.archive,image.offset,data.data(),static_cast<unsigned>(bytes))!=bytes ||
        std::memcmp(data.data(),"GT1G",4) || word(data,8)!=data.size()) return image;

    const size_t table=word(data,12), count=word(data,16);
    if (table<28 || !count || table+4*count>data.size()) return image;

    const size_t start=table+word(data,table), end=count>1 ? table+word(data,table+4) : data.size();
    if (start<table+4*count || start+8>end || end>data.size() || data[start]>>4!=1 ||
        (data[start+1]!=8 && data[start+1]!=0x5b) || data[start+3]) return image;

    size_t pixels=start+8;
    if (data[start+7]==16) {
      if (pixels+12>end || word(data,pixels)!=12) return image;
      pixels+=12;
    }

    image.width=1u<<(data[start+2]&15);
    image.height=1u<<(data[start+2]>>4);
    if (image.width*image.height!=end-pixels ||
        (n==11 ? image.width<2034 || image.height<594 : image.width!=1024 || image.height!=1024)) return image;

    D3D11_TEXTURE2D_DESC desc{};
    desc.Width=image.width;
    desc.Height=image.height;
    desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
    desc.Format=DXGI_FORMAT_BC3_UNORM;
    desc.Usage=D3D11_USAGE_IMMUTABLE;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA source{data.data()+pixels,image.width*4,0};
    ComPtr<ID3D11Texture2D> texture;
    if (SUCCEEDED(device->CreateTexture2D(&desc,&source,&texture)))
      device->CreateShaderResourceView(texture.Get(),nullptr,&image.view);

    return image;
  }
};
