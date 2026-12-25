struct TitleWheelOutput {
  struct Motion {
    int start, delta, milliseconds;
    std::chrono::steady_clock::time_point started;
  };

  struct Highlights {
    std::uint64_t acquired;
    int equipped;
    std::chrono::steady_clock::time_point started;
  };

  ComPtr<ID3D11DeviceContext> context;
  ComPtr<ID3D11DeviceContext> recording;
  ComPtr<ID3D11ShaderResourceView> marker, marker_srgb, image, image_srgb;
  ComPtr<ID3D11Buffer> transform, brightness;
  std::array<ComPtr<ID3D11CommandList>, 6> commands;
  std::array<ComPtr<ID3D11CommandList>, 63> cells;
  std::array<ComPtr<ID3D11CommandList>, 63> pulsing_cells;
  std::array<ComPtr<ID3D11CommandList>, 6> merged;
  std::atomic<std::shared_ptr<const Motion>> motion;
  std::atomic<std::shared_ptr<const Highlights>> highlights;
  std::shared_ptr<const Highlights> displayed_highlights;
  int displayed{-1};
  unsigned merged_attempts{};
};

std::atomic<std::shared_ptr<TitleWheelOutput>> title_wheel_output;

bool start_title_wheel(void *marker, std::span<void *const> textures,
                       std::span<const std::byte> mesh, std::span<const std::byte> vertex_code,
                       std::span<const std::byte> pixel_code, std::span<const std::byte> cell_code,
                       std::span<const std::byte> spread_code, std::span<const std::byte> glow_code) {
  struct Draw { std::uint32_t vertex, index, count, material, model; };
  if (mesh.size() < 16 || std::memcmp(mesh.data(), "S8WM", 4))
    return false;

  std::uint32_t fields[3];
  std::memcpy(fields, mesh.data() + 4, sizeof(fields));
  const auto [version, vertex_count, index_count] = fields;
  const bool raised = version == 2;
  const std::size_t draw_count = raised ? 70 : 7;
  const std::size_t header_size = 16 + draw_count * sizeof(Draw);
  constexpr UINT stride = 5 * sizeof(float);
  const auto vertex_bytes = static_cast<std::uint64_t>(vertex_count) * stride;
  const auto index_bytes = static_cast<std::uint64_t>(index_count) * sizeof(std::uint16_t);
  if ((version != 1 && !raised) ||
      (raised ? textures.size() != 37 && textures.size() != 39 : textures.size() != 13) ||
      !vertex_count || !index_count || vertex_bytes > UINT_MAX || index_bytes > UINT_MAX ||
      mesh.size() != header_size + vertex_bytes + index_bytes)
    return false;

  std::array<Draw, 70> draws;
  std::memcpy(draws.data(), mesh.data() + 16, draw_count * sizeof(Draw));
  const auto *vertices = mesh.data() + header_size;
  const auto *indices = vertices + vertex_bytes;

  for (std::size_t i = 0; i < draw_count; ++i) {
    const auto &draw = draws[i];
    if (draw.vertex >= vertex_count || draw.index > index_count || draw.count > index_count - draw.index ||
        !draw.count || draw.count % 3 || draw.vertex > INT_MAX ||
        (i >= 7 && (draw.material < 13 || draw.material >= textures.size() - 1)))
      return false;

    for (std::uint32_t j = 0; j < draw.count; ++j) {
      std::uint16_t index;
      std::memcpy(&index, indices + (static_cast<std::size_t>(draw.index) + j) * sizeof(index), sizeof(index));
      if (index >= vertex_count - draw.vertex)
        return false;
    }
  }

  auto wheel = std::make_shared<TitleWheelOutput>();
  wheel->marker = native_field<ID3D11ShaderResourceView *>(marker, 0x08);
  wheel->marker_srgb = native_field<ID3D11ShaderResourceView *>(marker, 0x10);
  if (!wheel->marker)
    return false;

  ComPtr<ID3D11Device> device;
  wheel->marker->GetDevice(&device);
  device->GetImmediateContext(&wheel->context);
  ComPtr<ID3D11DeviceContext> recording;
  ComPtr<ID3D11VertexShader> vertex_shader;
  ComPtr<ID3D11PixelShader> pixel_shader;
  ComPtr<ID3D11InputLayout> input;

  const D3D11_INPUT_ELEMENT_DESC layout[]{
      {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}};

  if (FAILED(device->CreateDeferredContext(0, &recording)) ||
      FAILED(device->CreateVertexShader(vertex_code.data(), vertex_code.size(), nullptr, &vertex_shader)) ||
      FAILED(device->CreatePixelShader(pixel_code.data(), pixel_code.size(), nullptr, &pixel_shader)) ||
      FAILED(device->CreateInputLayout(layout, 2, vertex_code.data(), vertex_code.size(), &input)))
    return false;

  ComPtr<ID3D11Buffer> vertex_buffer, index_buffer;
  const D3D11_BUFFER_DESC vertex_desc{static_cast<UINT>(vertex_bytes), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER};
  const D3D11_BUFFER_DESC index_desc{static_cast<UINT>(index_bytes), D3D11_USAGE_IMMUTABLE, D3D11_BIND_INDEX_BUFFER};
  const D3D11_BUFFER_DESC transform_desc{16, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER};
  const D3D11_SUBRESOURCE_DATA vertex_data{vertices}, index_data{indices};
  if (FAILED(device->CreateBuffer(&vertex_desc, &vertex_data, &vertex_buffer)) ||
      FAILED(device->CreateBuffer(&index_desc, &index_data, &index_buffer)) ||
      FAILED(device->CreateBuffer(&transform_desc, nullptr, &wheel->transform)))
    return false;

  D3D11_TEXTURE2D_DESC target_desc{};
  target_desc.Width = 1920;
  target_desc.Height = 1080;
  target_desc.MipLevels = target_desc.ArraySize = target_desc.SampleDesc.Count = 1;
  target_desc.Format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
  target_desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

  auto depth_desc = target_desc;
  depth_desc.Format = DXGI_FORMAT_D32_FLOAT;
  depth_desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
  ComPtr<ID3D11Texture2D> target, depth;
  ComPtr<ID3D11RenderTargetView> color_view;
  ComPtr<ID3D11DepthStencilView> depth_view;
  D3D11_RENDER_TARGET_VIEW_DESC color_desc{};
  color_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  color_desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

  D3D11_SHADER_RESOURCE_VIEW_DESC image_desc{};
  image_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  image_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  image_desc.Texture2D.MipLevels = 1;

  auto image_srgb_desc = image_desc;
  image_srgb_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
  if (FAILED(device->CreateTexture2D(&target_desc, nullptr, &target)) ||
      FAILED(device->CreateRenderTargetView(target.Get(), &color_desc, &color_view)) ||
      FAILED(device->CreateShaderResourceView(target.Get(), &image_desc, &wheel->image)) ||
      FAILED(device->CreateShaderResourceView(target.Get(), &image_srgb_desc, &wheel->image_srgb)) ||
      FAILED(device->CreateTexture2D(&depth_desc, nullptr, &depth)) ||
      FAILED(device->CreateDepthStencilView(depth.Get(), nullptr, &depth_view)))
    return false;

  D3D11_RASTERIZER_DESC raster_desc{};
  raster_desc.FillMode = D3D11_FILL_SOLID;
  raster_desc.CullMode = D3D11_CULL_NONE;
  raster_desc.DepthClipEnable = TRUE;

  D3D11_BLEND_DESC blend_desc{};
  blend_desc.RenderTarget[0] = {
    TRUE, D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_INV_SRC_ALPHA, D3D11_BLEND_OP_ADD,
                                D3D11_BLEND_ONE, D3D11_BLEND_INV_SRC_ALPHA, D3D11_BLEND_OP_ADD,
                                D3D11_COLOR_WRITE_ENABLE_ALL
  };

  D3D11_SAMPLER_DESC sampler_desc{};
  sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
  sampler_desc.AddressU = sampler_desc.AddressV = sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
  sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;

  ComPtr<ID3D11RasterizerState> raster;
  ComPtr<ID3D11BlendState> blend;
  ComPtr<ID3D11SamplerState> sampler;
  if (FAILED(device->CreateRasterizerState(&raster_desc, &raster)) ||
      FAILED(device->CreateBlendState(&blend_desc, &blend)) ||
      FAILED(device->CreateSamplerState(&sampler_desc, &sampler)))
    return false;

  std::array<ID3D11ShaderResourceView *, 39> materials{};
  std::array<pungun_atlas::View,39> pages;
  std::array<pungun_atlas::Address,39> addresses{};
  std::array<ComPtr<ID3D11Buffer>,39> offsets;
  ComPtr<ID3D11PixelShader> direct_body, direct_cell, direct_glow;

  for (std::size_t i = 0; i < textures.size(); ++i) {
    materials[i] = native_field<ID3D11ShaderResourceView *>(textures[i], 0x08);
    if (!materials[i])
      return false;
    pages[i]=pungun_atlas::lookup(materials[i],addresses[i]);
  }

  if (std::any_of(pages.begin(),pages.end(),[](auto &v){return v.Get()!=nullptr;})) {
    if(!pungun_atlas::pixelShader(device.Get(),"wheel-direct.cso",direct_body) ||
       !pungun_atlas::pixelShader(device.Get(),"wheel-cell.cso",direct_cell) ||
       !pungun_atlas::pixelShader(device.Get(),"wheel-glow.cso",direct_glow))return false;
    for(size_t i=0;i<textures.size();++i)if(pages[i]){
      if(i+1<textures.size())addresses[i].bright=addresses[i+1].offset;
      D3D11_BUFFER_DESC d{16,D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER};
      D3D11_SUBRESOURCE_DATA data{&addresses[i]};
      if(FAILED(device->CreateBuffer(&d,&data,&offsets[i])))return false;
    }
  }

  const D3D11_VIEWPORT viewport{0, 0, 1920, 1080, 0, 1};
  constexpr float transparent[4]{};
  constexpr UINT offset = 0;

  auto record_wheel_state = [&] {
    recording->IASetVertexBuffers(0, 1, vertex_buffer.GetAddressOf(), &stride, &offset);
    recording->IASetIndexBuffer(index_buffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    recording->IASetInputLayout(input.Get());
    recording->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    recording->VSSetShader(vertex_shader.Get(), nullptr, 0);
    recording->VSSetConstantBuffers(0, 1, wheel->transform.GetAddressOf());
    recording->PSSetShader(pixel_shader.Get(), nullptr, 0);
    recording->PSSetSamplers(0, 1, sampler.GetAddressOf());
    recording->RSSetViewports(1, &viewport);
    recording->RSSetState(raster.Get());
    recording->OMSetRenderTargets(1, color_view.GetAddressOf(), depth_view.Get());
    recording->OMSetBlendState(blend.Get(), nullptr, ~0u);
  };

  ComPtr<ID3D11GeometryShader> spread_shader;
  ComPtr<ID3D11PixelShader> glow_shader;
  ComPtr<ID3D11DepthStencilState> glow_depth;

  auto record_glow = [&](const Draw &draw, ID3D11ShaderResourceView *art, ID3D11Buffer *brightness) {
    recording->GSSetShader(spread_shader.Get(), nullptr, 0);
    recording->PSSetShader(pages[draw.material]?direct_glow.Get():glow_shader.Get(), nullptr, 0);
    recording->PSSetConstantBuffers(0, 1, &brightness);
    recording->PSSetShaderResources(0, 1, &art);
    recording->OMSetDepthStencilState(glow_depth.Get(), 0);
    recording->DrawIndexed(draw.count, draw.index, static_cast<INT>(draw.vertex));
    recording->OMSetDepthStencilState(nullptr, 0);
    recording->GSSetShader(nullptr, nullptr, 0);
  };

  if (raised) {
    constexpr float acquired_brightness[4]{0.32f, 0.0f};
    const D3D11_BUFFER_DESC steady_desc{16, D3D11_USAGE_IMMUTABLE, D3D11_BIND_CONSTANT_BUFFER};
    const D3D11_BUFFER_DESC pulse_desc{16, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER,
                                       D3D11_CPU_ACCESS_WRITE};
    const D3D11_SUBRESOURCE_DATA steady_data{acquired_brightness};
    ComPtr<ID3D11Buffer> steady_brightness;
    ComPtr<ID3D11PixelShader> cell_shader;
    D3D11_DEPTH_STENCIL_DESC glow_depth_desc{};
    glow_depth_desc.DepthFunc = D3D11_COMPARISON_ALWAYS;

    glow_depth_desc.FrontFace = {
      D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP,
                                 D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_ALWAYS
    };

    glow_depth_desc.BackFace = glow_depth_desc.FrontFace;
    if (FAILED(device->CreatePixelShader(cell_code.data(), cell_code.size(), nullptr,
                                         &cell_shader)) ||
        FAILED(device->CreateBuffer(&pulse_desc, &steady_data, &wheel->brightness)) ||
        FAILED(device->CreateBuffer(&steady_desc, &steady_data, &steady_brightness)) ||
        FAILED(device->CreateGeometryShader(spread_code.data(), spread_code.size(),
                                            nullptr, &spread_shader)) ||
        FAILED(device->CreatePixelShader(glow_code.data(), glow_code.size(),
                                         nullptr, &glow_shader)) ||
        FAILED(device->CreateDepthStencilState(&glow_depth_desc, &glow_depth)))
      return false;

    for (std::size_t i = 0; i < wheel->cells.size(); ++i) {
      const auto &draw = draws[i + 7];
      auto record_cell = [&](ID3D11Buffer *brightness, ID3D11CommandList **commands) {
        record_wheel_state();
        auto m=draw.material;
        if(pages[m])recording->PSSetConstantBuffers(4,1,offsets[m].GetAddressOf());
        record_glow(draw, pages[m]?pages[m].Get():materials[m+1], brightness);
        recording->PSSetShader(pages[m]?direct_cell.Get():cell_shader.Get(), nullptr, 0);
        recording->PSSetConstantBuffers(0, 1, &brightness);
        if(pages[m])recording->PSSetShaderResources(0,1,pages[m].GetAddressOf());
        else recording->PSSetShaderResources(0, 2, &materials[m]);
        recording->DrawIndexed(draw.count, draw.index, static_cast<INT>(draw.vertex));

        return recording->FinishCommandList(FALSE, commands);
      };

      if (FAILED(record_cell(steady_brightness.Get(), wheel->cells[i].GetAddressOf())) ||
          FAILED(record_cell(wheel->brightness.Get(), wheel->pulsing_cells[i].GetAddressOf())))
        return false;
    }
  }

  for (std::size_t selected = 0; selected < wheel->commands.size(); ++selected) {
    record_wheel_state();
    recording->ClearRenderTargetView(color_view.Get(), transparent);
    recording->ClearDepthStencilView(depth_view.Get(), D3D11_CLEAR_DEPTH, 1, 0);

    for (std::size_t i = 0; i < 7; ++i) {
      const auto &draw = draws[i];
      const auto material = i == 0 ? 0 : 2 * i - 1 + (i == selected + 1);
      recording->PSSetShader(pages[material]?direct_body.Get():pixel_shader.Get(),nullptr,0);
      if(pages[material]) {
        recording->PSSetConstantBuffers(4,1,offsets[material].GetAddressOf());
        recording->PSSetShaderResources(0,1,pages[material].GetAddressOf());
      }else recording->PSSetShaderResources(0, 1, &materials[material]);

      recording->DrawIndexed(draw.count, draw.index, static_cast<INT>(draw.vertex));
    }

    if (FAILED(recording->FinishCommandList(FALSE, &wheel->commands[selected])))
      return false;
  }

  wheel->recording = std::move(recording);
  if (!install_title_render_hooks(wheel->context.Get()))
    return false;

  title_wheel_output.store(std::move(wheel));
  return true;
}

void update_title_wheel(ID3D11DeviceContext *context, TitleWheelOutput &wheel) {
  const auto motion = wheel.motion.load();
  const auto highlights = wheel.highlights.load();
  const auto now = std::chrono::steady_clock::now();
  int position = 0;

  if (motion) {
    position = motion->start;
    if (motion->milliseconds) {
      const auto elapsed = std::chrono::duration<double, std::milli>(
          now - motion->started).count();
      position += static_cast<int>(motion->delta * (std::min)(1.0, elapsed / motion->milliseconds));
    }

    position = (position + 360000) % 360000;
  }

  const int equipped = highlights ? highlights->equipped : -1;
  if (position == wheel.displayed && highlights == wheel.displayed_highlights && equipped < 0)
    return;

  if (position != wheel.displayed) {
    const float angle = position * 0.000017453292519943295f;
    const float transform[4]{std::sin(angle), std::cos(angle), 0, 0};
    context->UpdateSubresource(wheel.transform.Get(), 0, nullptr, transform, 0, 0);
  }

  const int selected = (position + 30000) / 60000 % 6;
  auto &merged = wheel.merged[selected];

  auto execute_parts = [&](ID3D11DeviceContext *target, BOOL restore) {
    target->ExecuteCommandList(wheel.commands[selected].Get(), restore);
    if (highlights && wheel.brightness) {
      for (std::size_t i = 0; i < wheel.cells.size(); ++i) {
        if (static_cast<int>(i) != equipped && (highlights->acquired & (std::uint64_t{1} << i)))
          target->ExecuteCommandList(wheel.cells[i].Get(), restore);
      }

      if (equipped >= 0)
        target->ExecuteCommandList(wheel.pulsing_cells[equipped].Get(), restore);
    }
  };

  if (highlights && wheel.brightness) {
    if (highlights != wheel.displayed_highlights) {
      wheel.merged = {};
      wheel.merged_attempts = 0;
    }

    const unsigned selected_bit = 1u << selected;
    if (!(wheel.merged_attempts & selected_bit)) {
      execute_parts(wheel.recording.Get(), FALSE);
      if (FAILED(wheel.recording->FinishCommandList(FALSE, merged.GetAddressOf())))
        merged.Reset();
      wheel.merged_attempts |= selected_bit;
    }

    if (equipped >= 0) {
      const double elapsed = std::chrono::duration<double, std::milli>(now - highlights->started).count();
      constexpr double pulse_period_ms = 4000.0 / 3.0;
      const double phase = std::fmod(elapsed, pulse_period_ms) / pulse_period_ms;
      const double rise = (1.0 - std::cos(phase * 6.283185307179586)) * 0.5;
      const float pulse[4]{static_cast<float>(rise), 1.0f};
      D3D11_MAPPED_SUBRESOURCE brightness{};

      if (SUCCEEDED(context->Map(wheel.brightness.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &brightness))) {
        std::memcpy(brightness.pData, pulse, sizeof(pulse));
        context->Unmap(wheel.brightness.Get(), 0);
      }
    }
  }

  if (highlights && merged)
    context->ExecuteCommandList(merged.Get(), TRUE);
  else
    execute_parts(context, TRUE);
  wheel.displayed = position;
  wheel.displayed_highlights = highlights;
}
