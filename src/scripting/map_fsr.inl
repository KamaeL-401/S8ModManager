#include "map_easu.h"
#include "map_rcas.h"
#include "map_rain.h"

struct MapRain {
  ComPtr<ID3D11CommandList> refract;
  ComPtr<ID3D11ShaderResourceView> image, srgb;

  bool create(ID3D11Device *device, ID3D11ShaderResourceView *wet, ID3D11ShaderResourceView *dry,
              D3D11_TEXTURE2D_DESC desc) {
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11ComputeShader> shader;
    ComPtr<ID3D11SamplerState> clamp;
    ComPtr<ID3D11Texture2D> target;
    ComPtr<ID3D11UnorderedAccessView> output;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_UNORDERED_ACCESS;

    D3D11_UNORDERED_ACCESS_VIEW_DESC write{DXGI_FORMAT_R8G8B8A8_UNORM,D3D11_UAV_DIMENSION_TEXTURE2D};
    D3D11_SHADER_RESOURCE_VIEW_DESC read{DXGI_FORMAT_R8G8B8A8_UNORM,D3D11_SRV_DIMENSION_TEXTURE2D};
    read.Texture2D.MipLevels=1;
    D3D11_SAMPLER_DESC sampler{};
    sampler.Filter=D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
    sampler.AddressU=sampler.AddressV=sampler.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.ComparisonFunc=D3D11_COMPARISON_NEVER;
    sampler.MaxAnisotropy=1;
    if (FAILED(device->CreateDeferredContext(0,&ctx)) ||
        FAILED(device->CreateComputeShader(mapRain,sizeof mapRain,nullptr,&shader)) ||
        FAILED(device->CreateSamplerState(&sampler,&clamp)) ||
        FAILED(device->CreateTexture2D(&desc,nullptr,&target)) ||
        FAILED(device->CreateUnorderedAccessView(target.Get(),&write,&output)) ||
        FAILED(device->CreateShaderResourceView(target.Get(),&read,&image)))return false;

    read.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    if(FAILED(device->CreateShaderResourceView(target.Get(),&read,&srgb)))return false;

    ID3D11ShaderResourceView *sources[]{wet,dry};
    ctx->CSSetShaderResources(0,2,sources);
    ctx->CSSetSamplers(0,1,clamp.GetAddressOf());
    ctx->CSSetShader(shader.Get(),nullptr,0);
    ctx->CSSetUnorderedAccessViews(0,1,output.GetAddressOf(),nullptr);
    ctx->Dispatch((desc.Width+7)/8,(desc.Height+7)/8,1);

    return SUCCEEDED(ctx->FinishCommandList(FALSE,&refract));
  }
};

// 명령 목록이 두 단계의 자원을 보유한다. 게임의 즉시 문맥 상태는 실행 뒤 복구한다.
struct MapFsr {
  ComPtr<ID3D11CommandList> normal, weather;
  ComPtr<ID3D11ShaderResourceView> image, srgb;

  bool create(ID3D11Device *device, ID3D11ShaderResourceView *input, ID3D11ShaderResourceView *dry,
              UINT width, UINT height, UINT outWidth, UINT outHeight, float dryWeight,
              ID3D11ShaderResourceView *glass=nullptr) {
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11ComputeShader> easu, rcas;
    ComPtr<ID3D11SamplerState> clamp;
    D3D11_SAMPLER_DESC sampler{};
    sampler.Filter=D3D11_FILTER_MIN_MAG_MIP_POINT;
    sampler.AddressU=sampler.AddressV=sampler.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.ComparisonFunc=D3D11_COMPARISON_NEVER;
    sampler.MaxAnisotropy=1;
    if (FAILED(device->CreateDeferredContext(0,&ctx)) ||
        FAILED(device->CreateComputeShader(mapEasu,sizeof mapEasu,nullptr,&easu)) ||
        FAILED(device->CreateComputeShader(mapRcas,sizeof mapRcas,nullptr,&rcas)) ||
        FAILED(device->CreateSamplerState(&sampler,&clamp))) return false;

    D3D11_TEXTURE2D_DESC desc{outWidth,outHeight,1,1,DXGI_FORMAT_R8G8B8A8_TYPELESS,{1,0},
                              D3D11_USAGE_DEFAULT,D3D11_BIND_UNORDERED_ACCESS|D3D11_BIND_SHADER_RESOURCE};
    D3D11_UNORDERED_ACCESS_VIEW_DESC write{DXGI_FORMAT_R8G8B8A8_UNORM,D3D11_UAV_DIMENSION_TEXTURE2D};
    D3D11_SHADER_RESOURCE_VIEW_DESC read{DXGI_FORMAT_R8G8B8A8_UNORM,D3D11_SRV_DIMENSION_TEXTURE2D};
    read.Texture2D.MipLevels=1;

    ComPtr<ID3D11Texture2D> scaled, sharpened;
    ComPtr<ID3D11UnorderedAccessView> first, last;
    ComPtr<ID3D11ShaderResourceView> intermediate;
    if (FAILED(device->CreateTexture2D(&desc,nullptr,&scaled)) ||
        FAILED(device->CreateTexture2D(&desc,nullptr,&sharpened)) ||
        FAILED(device->CreateUnorderedAccessView(scaled.Get(),&write,&first)) ||
        FAILED(device->CreateUnorderedAccessView(sharpened.Get(),&write,&last)) ||
        FAILED(device->CreateShaderResourceView(scaled.Get(),&read,&intermediate)) ||
        FAILED(device->CreateShaderResourceView(sharpened.Get(),&read,&image))) return false;

    read.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    if (FAILED(device->CreateShaderResourceView(sharpened.Get(),&read,&srgb))) return false;

    for (int wet=0;wet<=(dry?1:0);++wet) {
      struct Params {
        UINT w,h,x,y; float weight,pad[3];
      } params{width,height,outWidth,outHeight,wet&&!glass?dryWeight:0.f,{}};

      D3D11_BUFFER_DESC bd{sizeof params,D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER};
      D3D11_SUBRESOURCE_DATA data{&params};
      ComPtr<ID3D11Buffer> constants;
      if (FAILED(device->CreateBuffer(&bd,&data,&constants))) return false;

      ID3D11ShaderResourceView *sources[]{wet&&glass?glass:input,wet?dry:input};
      ctx->CSSetConstantBuffers(0,1,constants.GetAddressOf());
      ctx->CSSetSamplers(0,1,clamp.GetAddressOf());
      ctx->CSSetShaderResources(0,2,sources);
      ctx->CSSetShader(easu.Get(),nullptr,0);
      ctx->CSSetUnorderedAccessViews(0,1,first.GetAddressOf(),nullptr);
      ctx->Dispatch((outWidth+7)/8,(outHeight+7)/8,1);
      ctx->CSSetUnorderedAccessViews(0,1,last.GetAddressOf(),nullptr);
      ctx->CSSetShaderResources(0,1,intermediate.GetAddressOf());
      ctx->CSSetShader(rcas.Get(),nullptr,0);
      ctx->Dispatch((outWidth+7)/8,(outHeight+7)/8,1);
      if (FAILED(ctx->FinishCommandList(FALSE,wet?weather.GetAddressOf():normal.GetAddressOf()))) return false;
    }

    return true;
  }
};
