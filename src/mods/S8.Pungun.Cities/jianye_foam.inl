// 수면 좌표 (-200,190)~(200,290). 정박선과 왕복선 윤곽은 서로 다른 채널에 둔다.
struct HarborFoam {
    ComPtr<ID3D11Buffer> clock;
    ComPtr<ID3D11CommandList> paint;
    ComPtr<ID3D11Texture2D> image;
    bool reported{};
};

bool prepare_foam(Device* dev,const float* strips,HarborFoam& f) {
    constexpr UINT width=2048,height=512;
    std::vector<BYTE> mask(width*height*2);
    for (int i=0;i<784;++i,strips+=48) {
        const int channel=(int(strips[7]*1024)-970)/12;
        if (channel>=2) continue;
        const float x=(strips[0]+20000)*.0512f,z=(strips[2]-19000)*.0512f;
        const float dx=(strips[36]-strips[0])*.0512f,dz=(strips[38]-strips[2])*.0512f;
        const float len=std::max(.0001f,dx*dx+dz*dz);
        for (int y=std::max(0,int(z+std::min(dz,0.f))-14);y<std::min(int(height),int(z+std::max(dz,0.f))+15);++y)
            for (int j=std::max(0,int(x+std::min(dx,0.f))-14);j<std::min(int(width),int(x+std::max(dx,0.f))+15);++j) {
                float a=j+.5f-x,b=y+.5f-z;
                const float t=std::clamp((a*dx+b*dz)/len,0.f,1.f);
                a-=t*dx; b-=t*dz;
                auto& m=mask[(y*width+j)*2+channel];
                m=std::max(m,BYTE(255*std::max(0.f,1-(a*a+b*b)/169.f)));
            }
    }
    D3D11_BUFFER_DESC bd{16,D3D11_USAGE_DEFAULT,D3D11_BIND_CONSTANT_BUFFER};
    if (FAILED(create_buffer(dev,&bd,nullptr,&f.clock))) return false;
    D3D11_TEXTURE2D_DESC td{width,height,1,1,DXGI_FORMAT_R8G8_UNORM,{1,0},
        D3D11_USAGE_IMMUTABLE,D3D11_BIND_SHADER_RESOURCE};
    D3D11_SUBRESOURCE_DATA data{mask.data(),width*2};
    ComPtr<ID3D11Texture2D> source;
    ComPtr<View> hull,image;
    if (FAILED(create_texture(dev,&td,&data,&source)) ||
        FAILED(create_view(dev,source.Get(),nullptr,&hull))) return false;
    td.Width=512; td.Height=448; td.MipLevels=6;
    td.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;
    td.Usage=D3D11_USAGE_DEFAULT;
    td.BindFlags|=D3D11_BIND_UNORDERED_ACCESS|D3D11_BIND_RENDER_TARGET;
    td.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11UnorderedAccessView> output;
    if (FAILED(create_texture(dev,&td,nullptr,&f.image)) ||
        FAILED(create_view(dev,f.image.Get(),nullptr,&image)) ||
        FAILED(dev->CreateUnorderedAccessView(f.image.Get(),nullptr,&output))) return false;
    constexpr char code[]=R"(
Texture2D<float2> hull:register(t0);
RWTexture2D<float4> foam:register(u0);
cbuffer State:register(b0){float seconds,dx,dz,speed;}
float hash(float2 p){
    float3 a=frac(p.xyx*float3(.1031,.1030,.0973));
    a+=dot(a,a.yzx+33.33);
    return frac((a.x+a.y)*a.z);
}
float noise(float2 p){
    float2 q=floor(p),r=frac(p);
    r=r*r*(3-2*r);
    return lerp(lerp(hash(q),hash(q+float2(1,0)),r.x),
                lerp(hash(q+float2(0,1)),hash(q+1),r.x),r.y);
}
// 진행률의 역함수로 각 지점에서 뱃머리가 지나간 뒤 흐른 시간을 구한다.
// 입항과 출항의 잔물결은 정박 중에도 각각 사라질 때까지 남는다.
float wake(float2 p,float dir,float bend){
    float s=(p.x-53+dir*15.6)/61;
    if(s<=0 || s>=1) return 0;
    float u=.5-sin(asin(1-2*s)/3);
    float age=seconds-(dir>0 ? 13*(1-u) : 19+13*u);
    if(age<0) age+=32;
    if(age>8) return 0;
    float center=260-6.75*smoothstep(0,1,1-3*u);
    // 양현으로 밀려난 물살은 배가 지나간 자리에 남아 각각 바깥으로 퍼진다.
    float force=saturate(5*u*(1-u));
    float reach=.22+3.6*(1-exp(-age*1.24))+age*(.54+.54*force);
    float across=abs(p.y-center)-reach+bend*(.21+.23*age);
    float fan=smoothstep(.12,3.2,age);
    float ridge=across/(.32+.46*fan);
    float spray=(across-.72*fan)/(.37+1.67*fan);
    float lip=(across-2.23*fan)/(.21+.18*fan);
    float ripple=(across+1.44*fan)/(.28+.23*fan);
    float crest=(1-.56*fan)*exp(-ridge*ridge)+.45*exp(-spray*spray);
    crest+=fan*(.34*exp(-lip*lip)+.30*exp(-ripple*ripple));
    return crest*force*smoothstep(0,.11,age)*(1-smoothstep(2.1,7.9,age));
}
[numthreads(8,8,1)]
void main(uint2 id:SV_DispatchThreadID){
    bool ferry=id.y>=320;
    float2 p=ferry?float2(30,243)+(float2(id)+float2(.5,-319.5))*float2(110./512,32./128):
        float2(id.y<160?-190:-10,204)+(float2(id.x,id.y%160)+.5)*float2(id.y<160?135./512:180./512,60./160);
    float2 q=(p-float2(-200,190)-(ferry?float2(dx,dz):0))*5.12-.5;
    int2 at=int2(floor(q));
    float2 f=frac(q);
    float2 field=lerp(lerp(hull[at],hull[at+int2(1,0)],f.x),
                      lerp(hull[at+int2(0,1)],hull[at+1],f.x),f.y);
    float edge=ferry?field.g:field.r;
    const float3 water=float3(.045,.078,.13);
    if(!ferry && edge==0){foam[id]=float4(water,-1);return;}
    float phase=seconds*.19634954;
    float2 tide=float2(cos(phase*2),sin(phase*2));
    float bend=noise(p*float2(.29,.46)+tide*.62)-.5;
    float trail=ferry?max(wake(p,1,bend),wake(p,-1,bend))*smoothstep(0,1.5,min(p.y-243,275-p.y)):0;
    if(edge+trail<.02){foam[id]=float4(water,-1);return;}
    // 큰 소용돌이로 거품을 나누고 작은 물살이 빈 곳 가장자리를 따라 흐르게 한다.
    float2 flow=p+float2(bend,-bend)*.91;
    float banks=noise(flow*float2(ferry?.55:.88,1.19)+tide*.83);
    float detail=noise(flow*float2(ferry?1.55:2.21,2.21)-tide.yx*.46+banks);
    float lace=1-smoothstep(.025,.17,abs(detail+.34*(banks-.5)-.5));
    float grain=hash(id);
    float radius=sqrt(saturate(1-edge));
    float rim=1-smoothstep(.02,.88,radius+.21*bend+.18*(detail-.5));
    float along=(p.x-53-dx)*(seconds<16?1:-1);
    float sideWash=ferry?.78-speed*.43*smoothstep(-10,12,along):.81;
    float mass=max(rim*sideWash,trail);
    float islands=.48*(banks-.5)+.37*bend+.23*(detail-.5);
    float coverage=mass+islands+(.26+.14*trail)*lace-.43-.41*grain-.28*(1-smoothstep(.05,.34,mass));
    float white=saturate(mass*(.28+.36*lace+.36*banks)+islands*.44+.10*trail*lace);
    float3 color=lerp(water,float3(.76,.90,.98),white*white);
    foam[id]=float4(color,clamp(3*coverage,-1,1));
})";
    ComPtr<ID3DBlob> blob,error;
    if (FAILED(D3DCompile(code,sizeof code-1,nullptr,nullptr,nullptr,"main","cs_5_0",
                          D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&blob,&error))) {
        if(error) material_log(static_cast<const char*>(error->GetBufferPointer()));
        return false;
    }
    ComPtr<ID3D11ComputeShader> shader;
    ComPtr<Context> commands;
    if (FAILED(dev->CreateComputeShader(blob->GetBufferPointer(),blob->GetBufferSize(),nullptr,&shader)) ||
        FAILED(dev->CreateDeferredContext(0,&commands))) return false;
    commands->CSSetShader(shader.Get(),nullptr,0);
    commands->CSSetConstantBuffers(0,1,f.clock.GetAddressOf());
    commands->CSSetShaderResources(0,1,hull.GetAddressOf());
    commands->CSSetUnorderedAccessViews(0,1,output.GetAddressOf(),nullptr);
    commands->Dispatch(64,56,1);
    ID3D11UnorderedAccessView* none=nullptr;
    commands->CSSetUnorderedAccessViews(0,1,&none,nullptr);
    commands->GenerateMips(image.Get());
    return SUCCEEDED(commands->FinishCommandList(FALSE,&f.paint));
}
