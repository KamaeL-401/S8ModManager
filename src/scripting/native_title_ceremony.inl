struct TitleCeremonyOutput {
  ComPtr<ID3D11DeviceContext> context;
  ComPtr<ID3D11ShaderResourceView> marker, marker_srgb, image;
  ComPtr<ID3D11CommandList> commands;
  std::array<ComPtr<ID3D11Buffer>, 10> motion;
  std::chrono::steady_clock::time_point started;
  std::atomic<std::int64_t> fade_started{-1};
};

std::atomic<std::shared_ptr<TitleCeremonyOutput>> title_ceremony_output;

bool start_title_ceremony(std::span<void *const, 4> textures,
                          std::span<const std::byte> mesh,
                          std::span<const std::byte> vertex_code,
                          std::span<const std::byte> pixel_code) {
  struct Vertex { float x, y, u, v; };
  constexpr std::size_t mesh_header = 12;
  constexpr std::uint32_t expected_header[]{0x4d433853, 1, 8};
  if (mesh.size() != mesh_header + 32 * sizeof(Vertex) ||
      std::memcmp(mesh.data(), expected_header, mesh_header) != 0)
    return false;

  auto output = std::make_shared<TitleCeremonyOutput>();
  std::array<ID3D11ShaderResourceView *, 4> images{};

  for (std::size_t i = 0; i < images.size(); ++i) {
    images[i] = native_field<ID3D11ShaderResourceView *>(textures[i], 0x08);
    if (!images[i])
      return false;
  }

  output->marker = images[0];
  output->marker_srgb = native_field<ID3D11ShaderResourceView *>(textures[0], 0x10);
  ComPtr<ID3D11Device> device;
  output->marker->GetDevice(&device);
  device->GetImmediateContext(&output->context);

  std::array<Vertex, 40> vertices{};
  constexpr Vertex quad[]{{-1, 1, 0, 0}, {1, 1, 1, 0}, {1, -1, 1, 1}, {-1, -1, 0, 1}};
  std::copy(std::begin(quad), std::end(quad), vertices.begin());
  std::copy(std::begin(quad), std::end(quad), vertices.begin() + 4);
  std::memcpy(vertices.data() + 8, mesh.data() + mesh_header, 32 * sizeof(Vertex));
  constexpr std::uint16_t indices[]{0, 1, 2, 0, 2, 3};
  D3D11_BUFFER_DESC vertex_desc{};
  vertex_desc.ByteWidth = sizeof(vertices);
  vertex_desc.Usage = D3D11_USAGE_IMMUTABLE;
  vertex_desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

  D3D11_BUFFER_DESC index_desc = vertex_desc;
  index_desc.ByteWidth = sizeof(indices);
  index_desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
  const D3D11_SUBRESOURCE_DATA vertex_data{vertices.data()}, index_data{indices};
  D3D11_BUFFER_DESC motion_desc{};
  motion_desc.ByteWidth = 16;
  motion_desc.Usage = D3D11_USAGE_DYNAMIC;
  motion_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
  motion_desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

  ComPtr<ID3D11Buffer> vertex_buffer, index_buffer;
  ComPtr<ID3D11VertexShader> vertex_shader;
  ComPtr<ID3D11PixelShader> pixel_shader;
  ComPtr<ID3D11InputLayout> layout;

  const D3D11_INPUT_ELEMENT_DESC elements[]{
      {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
      {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0}};

  if (FAILED(device->CreateBuffer(&vertex_desc, &vertex_data, &vertex_buffer)) ||
      FAILED(device->CreateBuffer(&index_desc, &index_data, &index_buffer)) ||
      FAILED(device->CreateVertexShader(vertex_code.data(), vertex_code.size(), nullptr, &vertex_shader)) ||
      FAILED(device->CreatePixelShader(pixel_code.data(), pixel_code.size(), nullptr, &pixel_shader)) ||
      FAILED(device->CreateInputLayout(elements, 2, vertex_code.data(), vertex_code.size(), &layout)))
    return false;

  for (auto &buffer : output->motion)
    if (FAILED(device->CreateBuffer(&motion_desc, nullptr, &buffer)))
      return false;

  D3D11_TEXTURE2D_DESC target_desc{};
  target_desc.Width = 1920;
  target_desc.Height = 1080;
  target_desc.MipLevels = target_desc.ArraySize = target_desc.SampleDesc.Count = 1;
  target_desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  target_desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

  D3D11_RASTERIZER_DESC raster_desc{};
  raster_desc.FillMode = D3D11_FILL_SOLID;
  raster_desc.CullMode = D3D11_CULL_NONE;
  raster_desc.DepthClipEnable = TRUE;

  D3D11_BLEND_DESC blend_desc{};
  blend_desc.RenderTarget[0] = {
    TRUE, D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_INV_SRC_ALPHA,
      D3D11_BLEND_OP_ADD, D3D11_BLEND_ONE, D3D11_BLEND_INV_SRC_ALPHA,
      D3D11_BLEND_OP_ADD, D3D11_COLOR_WRITE_ENABLE_ALL
  };

  D3D11_SAMPLER_DESC sampler_desc{};
  sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
  sampler_desc.AddressU = sampler_desc.AddressV = sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
  sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;

  ComPtr<ID3D11Texture2D> target;
  ComPtr<ID3D11RenderTargetView> target_view;
  ComPtr<ID3D11RasterizerState> raster;
  ComPtr<ID3D11BlendState> blend;
  ComPtr<ID3D11SamplerState> sampler;
  ComPtr<ID3D11DeviceContext> recording;
  if (FAILED(device->CreateTexture2D(&target_desc, nullptr, &target)) ||
      FAILED(device->CreateRenderTargetView(target.Get(), nullptr, &target_view)) ||
      FAILED(device->CreateShaderResourceView(target.Get(), nullptr, &output->image)) ||
      FAILED(device->CreateRasterizerState(&raster_desc, &raster)) ||
      FAILED(device->CreateBlendState(&blend_desc, &blend)) ||
      FAILED(device->CreateSamplerState(&sampler_desc, &sampler)) ||
      FAILED(device->CreateDeferredContext(0, &recording)))
    return false;

  constexpr FLOAT clear[4]{};
  constexpr UINT stride = sizeof(Vertex), offset = 0;
  const D3D11_VIEWPORT viewport{0, 0, 1920, 1080, 0, 1};
  recording->ClearRenderTargetView(target_view.Get(), clear);
  recording->IASetVertexBuffers(0, 1, vertex_buffer.GetAddressOf(), &stride, &offset);
  recording->IASetIndexBuffer(index_buffer.Get(), DXGI_FORMAT_R16_UINT, 0);
  recording->IASetInputLayout(layout.Get());
  recording->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  recording->VSSetShader(vertex_shader.Get(), nullptr, 0);
  recording->PSSetShader(pixel_shader.Get(), nullptr, 0);
  recording->PSSetSamplers(0, 1, sampler.GetAddressOf());
  recording->RSSetViewports(1, &viewport);
  recording->RSSetState(raster.Get());
  recording->OMSetRenderTargets(1, target_view.GetAddressOf(), nullptr);
  recording->OMSetBlendState(blend.Get(), nullptr, ~0u);

  for (std::size_t i = 0; i < output->motion.size(); ++i) {
    recording->VSSetConstantBuffers(0, 1, output->motion[i].GetAddressOf());
    auto *image = images[i == 0 ? 1 : i == 1 ? 2 : 3];
    recording->PSSetShaderResources(0, 1, &image);
    recording->DrawIndexed(6, 0, static_cast<INT>(4 * i));
  }

  if (FAILED(recording->FinishCommandList(FALSE, &output->commands)) ||
      !install_title_render_hooks(output->context.Get()))
    return false;

  output->started = std::chrono::steady_clock::now();
  title_ceremony_output.store(std::move(output));
  return true;
}

void update_title_ceremony(ID3D11DeviceContext *context, const TitleCeremonyOutput &output) {
  const auto now = std::chrono::steady_clock::now();
  const auto elapsed = std::chrono::duration<float>(now - output.started).count();
  const auto fade_started = output.fade_started.load();
  const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
  const float opacity = fade_started < 0 ? 1.0f :
      1.0f - (std::clamp)((static_cast<float>(now_ms - fade_started) - 250.0f) / 250.0f, 0.0f, 1.0f);

  for (std::size_t i = 0; i < output.motion.size(); ++i) {
    D3D11_MAPPED_SUBRESOURCE mapped{};
    if (FAILED(context->Map(output.motion[i].Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
      return;

    const float values[]{elapsed, static_cast<float>(i), opacity, 0};
    std::memcpy(mapped.pData, values, sizeof(values));
    context->Unmap(output.motion[i].Get(), 0);
  }

  context->ExecuteCommandList(output.commands.Get(), TRUE);
}
