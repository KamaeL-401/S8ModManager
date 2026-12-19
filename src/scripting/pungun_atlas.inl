namespace pungun_atlas {
  const auto folder = [] {
    wchar_t exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    return std::filesystem::path(exe).parent_path() / L"scripts/mods/s8.pungun/atlas-direct";
  }();
  using File = map_view_detail::MappedFile;
  bool pixelShader(ID3D11Device *dev, const char *name, ComPtr<ID3D11PixelShader> &shader) {
    File f((folder / name).c_str());
    return f.size && SUCCEEDED(dev->CreatePixelShader(f.data, f.size, nullptr, &shader));
  }
}
