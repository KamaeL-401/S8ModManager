// 풍운 시험 자원만 처리한다. 판과 연출에서 기존 그림을 요청한 동안만 대체한다.
namespace pungun_atlas {
  using Texture = ComPtr<ID3D11Texture2D>;

  struct Rect {
    UINT u, v, x, y, w, h;
  };

  struct Item {
    std::string group, name, hash, page;
    UINT width{}, height{}, pw{}, ph{}, offset{};
    std::vector<Rect> regions;
  };

  const auto folder = [] {
    wchar_t exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    return std::filesystem::path(exe).parent_path() / L"scripts/mods/s8.pungun/atlas-direct";
  }();

  const auto &items() {
    static const auto entries = [] {
      std::vector<Item> result;
      std::ifstream stream(folder / "index.txt");
      Item item;
      UINT count;

      while (stream >> item.group >> item.name >> item.hash >> item.page >> item.width >> item.height >> item.pw >>
             item.ph >> item.offset >> count) {
        if (count > 32 || item.page.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-.") != std::string::npos ||
            item.page.find("..") != std::string::npos || item.name.find_first_of("/\\:") != std::string::npos)
          return std::vector<Item>{};

        if ((item.pw || item.ph) && (count != 1 || !item.pw || !item.ph))
          return std::vector<Item>{};

        item.regions.resize(count);
        for (auto &r : item.regions)
          if (!(stream >> r.u >> r.v >> r.x >> r.y >> r.w >> r.h) || std::uint64_t(r.u) + r.w > item.pw ||
              std::uint64_t(r.v) + r.h > item.ph || std::uint64_t(r.x) + r.w > item.width ||
              std::uint64_t(r.y) + r.h > item.height)
            return std::vector<Item>{};

        result.push_back(item);
      }

      return result;
    }();
    return entries;
  }

  std::string digest(const void *data, UINT size) {
    unsigned char raw[32];
    if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, (PUCHAR)data, size, raw, sizeof raw) < 0)
      return {};

    constexpr char digits[] = "0123456789abcdef";
    std::string s;

    for (auto v : raw) {
      s += digits[v >> 4];
      s += digits[v & 15];
    }

    return s;
  }

  using View = ComPtr<ID3D11ShaderResourceView>;
  using File = map_view_detail::MappedFile;

  void report(const std::string &line) {
    static std::mutex guard;
    std::lock_guard lock(guard);
    std::ofstream(folder / "direct.log", std::ios::app) << GetCurrentProcessId() << " " << line << "\n";
  }

  bool rawView(ID3D11Device *dev, const File &file, View &view) {
    if (!file.size || file.size > 32 * 1024 * 1024 || file.size % 4)
      return false;

    D3D11_BUFFER_DESC desc{UINT(file.size), D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0,
                           D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS};
    D3D11_SUBRESOURCE_DATA data{file.data};
    ComPtr<ID3D11Buffer> buffer;
    D3D11_SHADER_RESOURCE_VIEW_DESC read{};
    read.Format = DXGI_FORMAT_R32_TYPELESS;
    read.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
    read.BufferEx.NumElements = desc.ByteWidth / 4;
    read.BufferEx.Flags = D3D11_BUFFEREX_SRV_FLAG_RAW;

    return SUCCEEDED(dev->CreateBuffer(&desc, &data, &buffer)) &&
           SUCCEEDED(dev->CreateShaderResourceView(buffer.Get(), &read, &view));
  }

  bool pixelShader(ID3D11Device *dev, const char *name, ComPtr<ID3D11PixelShader> &shader) {
    File f((folder / name).c_str());
    return f.size && SUCCEEDED(dev->CreatePixelShader(f.data, f.size, nullptr, &shader));
  }

  bool directRoad(ID3D11Device *dev, const D3D11_TEXTURE2D_DESC &desc, const void *data, View &view) {
    if (items().empty() || desc.Width != 8192 || desc.Height != 8192 || desc.MipLevels != 14 ||
        desc.Format != DXGI_FORMAT_R8_UNORM ||
        GetFileAttributesW((folder / "baseline").c_str()) != INVALID_FILE_ATTRIBUTES ||
        digest(data, 89478485) != "91dbfa29ab0c40d3e0ee6439d0cba7dc1932d75709e7252b0f721e1e10b3bf48")
      return false;

    File file((folder / "map.bin").c_str());
    if (file.size != 4762368 || !rawView(dev, file, view))
      return false;

    report("map direct " + std::to_string(file.size));
    return true;
  }

  // 작은 표식에 직접 참조할 자원과 좌표만 연결한다. 전체 그림은 만들지 않는다.
  constexpr GUID pageKey{0x38262351, 0x3f90, 0x4f7e, {0xb6, 0xf2, 0xe8, 0x90, 0xe5, 0x4a, 0x9e, 0x0d}};
  constexpr GUID itemKey{0x96b94966, 0x7dc1, 0x48d5, {0xa8, 0x4a, 0x31, 0xfb, 0xa4, 0xe3, 0x15, 0x0c}};

  struct Address {
    UINT w, h, offset, bright;
  };

  View lookup(ID3D11ShaderResourceView *marker, Address &address) {
    ComPtr<ID3D11Resource> resource;
    marker->GetResource(&resource);
    UINT size = sizeof address;
    if (FAILED(resource->GetPrivateData(itemKey, &size, &address)))
      return {};

    View v;
    size = sizeof(void *);
    resource->GetPrivateData(pageKey, &size, v.GetAddressOf());

    return v;
  }

  struct Pool {
    ComPtr<ID3D11Buffer> heap;
    std::unique_ptr<File> data;
    std::vector<bool> loaded;
  };

  struct Page {
    Texture sheet;
    View raw;
    std::shared_ptr<Pool> pool;
  };

  struct Batch {
    std::unordered_map<std::string, Page> pages;
  };

  struct Mapping {
    Texture image;
    std::shared_ptr<Pool> pool;
    std::vector<UINT> indices;
    UINT columns;
  };

  std::mutex pendingMutex;
  std::vector<Mapping> pending;
  std::atomic<bool> hasWork{};
  std::atomic<bool> active{};
  bool tiled{};

  void flush(ID3D11DeviceContext *context) {
    if (!hasWork || context->GetType() != D3D11_DEVICE_CONTEXT_IMMEDIATE)
      return;

    std::vector<Mapping> work;
    {
      std::lock_guard lock(pendingMutex);
      work.swap(pending);
      hasWork = false;
    }

    ComPtr<ID3D11DeviceContext2> ctx;
    if (FAILED(context->QueryInterface(IID_PPV_ARGS(&ctx))))
      return;

    for (auto &m : work) {
      auto &pool = *m.pool;
      const auto n = UINT(m.indices.size());
      D3D11_TILED_RESOURCE_COORDINATE origin{};
      D3D11_TILE_REGION_SIZE all{n, FALSE};
      std::vector<UINT> ones(n, 1);
      auto hr = ctx->UpdateTileMappings(m.image.Get(), 1, &origin, &all, pool.heap.Get(), n, nullptr, m.indices.data(),
                                        ones.data(), D3D11_TILE_MAPPING_NO_OVERWRITE);

      if (FAILED(hr)) {
        report("mapping failed " + std::to_string(hr));
        continue;
      }

      ctx->TiledResourceBarrier(nullptr, m.image.Get());
      for (UINT j = 0; j < n; ++j) {
        UINT slot = m.indices[j];
        if (pool.loaded[slot])
          continue;

        UINT count = 1;
        while (j + count < n && m.indices[j + count] == slot + count && !pool.loaded[slot + count])
          ++count;
        D3D11_TILED_RESOURCE_COORDINATE at{j % m.columns, j / m.columns, 0, 0};
        D3D11_TILE_REGION_SIZE range{count, FALSE};
        ctx->UpdateTiles(m.image.Get(), &at, &range, pool.data->data + slot * 65536, D3D11_TILE_COPY_NO_OVERWRITE);

        std::fill_n(pool.loaded.begin() + slot, count, true);
        j += count - 1;
      }

      ctx->TiledResourceBarrier(m.image.Get(), nullptr);
    }
  }

  using CreateTexture = HRESULT(STDMETHODCALLTYPE *)(ID3D11Device *, const D3D11_TEXTURE2D_DESC *,
                                                     const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
  CreateTexture original{};
  struct Scope;
  thread_local Scope *current{};

  struct Scope {
    Batch &cache;
    const Item *item{};
    const Item *applied{};
    Scope *previous;

    Scope(Batch &pages, const void *data, UINT size) : cache(pages), previous(std::exchange(current, this)) {
      if (active && size >= 56) {
        auto key = digest(data, size);
        for (auto &entry : items())
          if (entry.hash == key) {
            item = &entry;
            break;
          }
      }
    }

    ~Scope() { current = previous; }
  };

  bool bind(ID3D11Device *dev, D3D11_TEXTURE2D_DESC desc, const Item &i, Page &page, Texture &image) {
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    const auto path = folder / (i.page + ".bin");

    if (i.pw) {
      if (!page.sheet) {
        File file(path.c_str());
        if (file.size != UINT64(i.pw) * i.ph)
          return false;

        desc.Width = i.pw;
        desc.Height = i.ph;
        D3D11_SUBRESOURCE_DATA data{file.data, 4 * i.pw};
        if (FAILED(original(dev, &desc, &data, &page.sheet)))
          return false;
      }

      image = page.sheet;
      return true;
    }

    if (i.group == "wheel-material" || i.group == "rim-source") {
      if (!page.raw && !rawView(dev, File(path.c_str()), page.raw))
        return false;

      desc.Width = desc.Height = 1;
      Address address{i.width, i.height, i.offset, 0};
      return SUCCEEDED(original(dev, &desc, nullptr, &image)) &&
             SUCCEEDED(image->SetPrivateDataInterface(pageKey, page.raw.Get())) &&
             SUCCEEDED(image->SetPrivateData(itemKey, sizeof address, &address));
    }

    if (!tiled)
      return false;

    UINT side = i.group == "scheme-title" ? 256 : 128;
    File ids((folder / (i.name + ".ids")).c_str());
    const UINT count = i.width / side * (i.height / side);
    if (!count || ids.size != count * 4)
      return false;

    if (!page.pool) {
      auto pool = std::make_shared<Pool>();
      pool->data = std::make_unique<File>(path.c_str());
      auto size = pool->data->size;
      if (!size || size % 65536 || size > 32 * 1024 * 1024)
        return false;

      D3D11_BUFFER_DESC d{UINT(size), D3D11_USAGE_DEFAULT, 0, 0, D3D11_RESOURCE_MISC_TILE_POOL};
      if (FAILED(dev->CreateBuffer(&d, nullptr, &pool->heap)))
        return false;

      pool->loaded.resize(size / 65536);
      page.pool = std::move(pool);
    }

    auto *start = reinterpret_cast<const UINT *>(ids.data);
    if (*std::max_element(start, start + count) >= page.pool->loaded.size())
      return false;

    desc.MiscFlags = D3D11_RESOURCE_MISC_TILED;
    if (FAILED(original(dev, &desc, nullptr, &image)))
      return false;
    if (FAILED(image->SetPrivateDataInterface(pageKey, page.pool->heap.Get())))
      return false;

    std::lock_guard lock(pendingMutex);
    pending.push_back({image, page.pool, {start, start + count}, i.width / side});
    hasWork = true;

    return true;
  }

  HRESULT STDMETHODCALLTYPE create(ID3D11Device *dev, const D3D11_TEXTURE2D_DESC *desc,
                                   const D3D11_SUBRESOURCE_DATA *data, ID3D11Texture2D **out) {
    auto *scope = current;
    if (!scope || !scope->item || !desc || !data || !out || desc->Width != scope->item->width ||
        desc->Height != scope->item->height || desc->MipLevels != 1 || desc->ArraySize != 1 ||
        desc->SampleDesc.Count != 1)
      return original(dev, desc, data, out);

    auto &i = *std::exchange(scope->item, nullptr);
    Texture image;
    if (bind(dev, *desc, i, scope->cache.pages[i.page], image)) {
      scope->applied = &i;
      *out = image.Detach();
      return S_OK;
    }

    report("fallback " + i.name);
    return original(dev, desc, data, out);
  }

  void install(ID3D11Device *dev) {
    if (items().empty())
      return;

    D3D11_FEATURE_DATA_D3D11_OPTIONS1 options{};
    tiled = SUCCEEDED(dev->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS1, &options, sizeof options)) &&
            options.TiledResourcesTier >= D3D11_TILED_RESOURCES_TIER_1;
    auto hook = ui_detail::create_hook((*reinterpret_cast<void ***>(dev))[5], reinterpret_cast<void *>(create));
    if (!hook)
      return;

    original = reinterpret_cast<CreateTexture>(hook->original);
    active = ui_detail::enable_hook(*hook) == 0;
    report("device tier " + std::to_string(options.TiledResourcesTier));
  }

  // 원본과 직접 참조는 별도 실행에서 측정한다. 이전 실행에서 남긴 장치 할당이 비교값에 섞이지 않게 한다.
  const bool baseline = GetFileAttributesW((folder / "baseline").c_str()) != INVALID_FILE_ATTRIBUTES;
  const bool measuring = GetFileAttributesW((folder / "measure").c_str()) != INVALID_FILE_ATTRIBUTES;
  std::atomic<bool> trialRequested{};

  struct Check {
    const Item *item;
    Texture texture;
    ComPtr<ID3D11Resource> staging;
  };

  // 제목 갱신에서는 시작만 알린다. 타일 그림 생성과 연결은 같은 화면 출력에서 끝낸다.
  struct Trial {
    size_t at{};
    Batch batch;
    std::deque<Check> held;
    unsigned settle{};
    bool sampled{};
  };

  void loadTrial(Trial &trial) {
    auto &at = trial.at;
    for (int j = 0; j < 12 && at < items().size(); ++j) {
      auto &i = items()[at++];
      File f((folder / "reference" / i.name).c_str());
      if (!f.size || f.size > 32 * 1024 * 1024) {
        report("missing " + i.name);
        continue;
      }

      struct {
        std::uintptr_t methods;
        const void *data;
        std::uint64_t size, position;
      } stream{native_ui_module + 0x271FA68, f.data, f.size, 0};

      Scope scope(trial.batch, f.data, baseline ? 0 : UINT(f.size));
      auto *atlas = reinterpret_cast<void *(*)(void *, void *, int, int)>(native_ui_module + 0x78E8D0)(
          *reinterpret_cast<void **>(native_ui_module + 0x2EA6880), &stream, 0, INT_MAX);
      if (!atlas) {
        report("missing " + i.name);
        continue;
      }

      Texture texture;
      if (auto *entry = native_field<void *>(atlas, 0x28)) {
        auto *view = native_field<ID3D11ShaderResourceView *>(entry, 8);
        if (view && (baseline || scope.applied == &i)) {
          ComPtr<ID3D11Resource> resource;
          view->GetResource(&resource);
          resource.As(&texture);
        }
      }

      if (texture)
        trial.held.push_back({&i, texture});
      else
        report("missing texture " + i.name);
      if (--native_field<UINT>(atlas, 8) == 0)
        reinterpret_cast<void (*)(void *)>(native_field<std::uintptr_t *>(atlas, 0)[3])(atlas);

      // 큰 그림은 한 장씩 연결한 뒤 다음 화면에서 계속한다. 이미 올린 그림은 모두 유지한다.
      if (!i.pw && i.group != "wheel-material" && i.group != "rim-source")
        break;
    }
  }

  std::optional<bool> readback(ID3D11Device *dev, ID3D11DeviceContext *ctx, Check &check) {
    auto &i = *check.item;
    File f((folder / "reference" / i.name).c_str());
    auto *expected = f.data + 56;
    D3D11_TEXTURE2D_DESC desc{};
    check.texture->GetDesc(&desc);

    if (desc.Width == 1) {
      View view;
      UINT size = sizeof(void *);
      if (FAILED(check.texture->GetPrivateData(pageKey, &size, view.GetAddressOf())))
        return false;

      Address a{};
      size = sizeof a;
      if (FAILED(check.texture->GetPrivateData(itemKey, &size, &a)))
        return false;

      ComPtr<ID3D11Resource> resource;
      view->GetResource(&resource);
      ComPtr<ID3D11Buffer> src, staging;
      if (FAILED(resource.As(&src)))
        return false;

      D3D11_BUFFER_DESC d{};
      src->GetDesc(&d);
      d.Usage = D3D11_USAGE_STAGING;
      d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
      d.BindFlags = d.MiscFlags = 0;

      if (!check.staging) {
        if (FAILED(dev->CreateBuffer(&d, nullptr, &staging)))
          return false;

        ctx->CopyResource(staging.Get(), src.Get());
        check.staging = staging;
        return std::nullopt;
      }

      D3D11_MAPPED_SUBRESOURCE mapped{};
      auto result = ctx->Map(check.staging.Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &mapped);
      if (result == DXGI_ERROR_WAS_STILL_DRAWING)
        return std::nullopt;
      if (FAILED(result))
        return false;

      const auto *pixels = static_cast<const UINT *>(mapped.pData);
      const auto *indices =
          reinterpret_cast<const unsigned short *>(static_cast<const std::byte *>(mapped.pData) + a.offset);
      bool ok = true;

      for (UINT y = 0; ok && y < a.h; ++y)
        for (UINT x = 0; x < a.w; ++x) {
          UINT pos = y * a.w + x;
          UINT k = i.group == "rim-source" ? indices[pos] + 65536 * ((y >= 512) + (y >= 768))
                                           : indices[(y / 8) * (a.w / 8) + x / 8] * 64 + y % 8 * 8 + x % 8;
          if (k >= d.ByteWidth / 4 || pixels[k] != reinterpret_cast<const UINT *>(expected)[pos]) {
            ok = false;
            break;
          }
        }

      ctx->Unmap(check.staging.Get(), 0);
      return ok;
    }

    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = desc.MiscFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    Texture staging;

    if (!check.staging) {
      if (FAILED(dev->CreateTexture2D(&desc, nullptr, &staging)))
        return false;

      ctx->CopyResource(staging.Get(), check.texture.Get());
      check.staging = staging;
      return std::nullopt;
    }

    D3D11_MAPPED_SUBRESOURCE mapped{};
    auto result = ctx->Map(check.staging.Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &mapped);
    if (result == DXGI_ERROR_WAS_STILL_DRAWING)
      return std::nullopt;
    if (FAILED(result))
      return false;

    UINT rowStart = i.ph ? i.regions.front().v / 4 : 0;
    UINT rows = i.height / (desc.Format == DXGI_FORMAT_BC3_TYPELESS || desc.Format == DXGI_FORMAT_BC3_UNORM ? 4 : 1);
    bool ok = true;
    for (UINT y = 0; ok && y < rows; ++y)
      ok = !memcmp(static_cast<const std::byte *>(mapped.pData) + (rowStart + y) * mapped.RowPitch,
                   expected + y * 4 * i.width, 4 * i.width);
    ctx->Unmap(check.staging.Get(), 0);

    return ok;
  }

  void usage(ID3D11Device *dev, const char *label) {
    ComPtr<IDXGIDevice> dx;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIAdapter3> budget;
    DXGI_QUERY_VIDEO_MEMORY_INFO info{};
    if (SUCCEEDED(dev->QueryInterface(IID_PPV_ARGS(&dx))) && SUCCEEDED(dx->GetAdapter(&adapter)) &&
        SUCCEEDED(adapter.As(&budget)) &&
        SUCCEEDED(budget->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &info)))
      report(std::string("usage ") + label + " " + std::to_string(info.CurrentUsage));
  }

  void present(IDXGISwapChain *chain) {
    static bool initialized{};
    static std::optional<Trial> trial;
    if (initialized && !hasWork && !trial && !trialRequested)
      return;

    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    if (FAILED(chain->GetDevice(IID_PPV_ARGS(&dev))))
      return;

    dev->GetImmediateContext(&ctx);
    if (!initialized) {
      initialized = true;
      install(dev.Get());
    }

    if (trialRequested.exchange(false)) {
      trial.emplace();
      report("trial render thread " + std::to_string(GetCurrentThreadId()));
      usage(dev.Get(), baseline ? "before-original" : "before-direct");
    }

    if (trial && trial->at < items().size())
      loadTrial(*trial);
    flush(ctx.Get());
    if (!trial || trial->at < items().size())
      return;

    auto &held = trial->held;
    if (!trial->sampled) {
      if (trial->settle == 0)
        trial->batch = {};
      if (++trial->settle < 3)
        return;

      if (held.empty() || held.size() != items().size()) {
        report("incomplete " + std::to_string(held.size()));
        trial.reset();
        return;
      }

      usage(dev.Get(), baseline ? "after-original" : "after-direct");
      report("held " + std::to_string(held.size()));
      trial->sampled = true;
      if (baseline) {
        trial.reset();
        return;
      }
    }

    if (!held.empty()) {
      for (size_t j = 0; j < 6 && j < held.size();) {
        auto &c = held[j];
        auto ok = readback(dev.Get(), ctx.Get(), c);
        if (!ok.has_value()) {
          ++j;
          continue;
        }

        report(c.item->group + " " + c.item->name + (*ok ? " match" : " mismatch"));
        held.erase(held.begin() + j);
      }

      if (held.empty()) {
        report("readback complete");
        trial.reset();
      }
    }
  }
} // namespace pungun_atlas
