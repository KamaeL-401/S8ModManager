#ifdef ROAD_ATLAS
#include "pungun-direct.hlsli"
#endif
// 지도 렌더 시험(native_map_view.inl). 색은 sRGB 값 그대로 다룬다.
cbuffer Camera : register(b0)
{
    row_major float4x4 viewProjection;
    float4 sun;   // 해 쪽 방향, 배를 타고 있음
    float4 view;  // 화면 중심(x, y), 배율, 지난 시간
    float4 actor;
    float4 motion; // w는 환경 없음 0, 봄부터 겨울까지 1~4
};

cbuffer Material : register(b1)
{
    float4 color;
    float4 other;
    float4 mixing; // 섞는 정도, 덧무늬 UV 배율(x, y), 섞는 방식
    float4 flags;  // 그림 있음, 덧무늬 있음, 알파 자르기
};

cbuffer MeshKind : register(b2) { float4 meshKind; }; // 말 1·장수 2·배 3, 뼈 수, 달리기 장수, 서 있기 장수
Buffer<float4> poses : register(t5); // 장 × 뼈 × 3줄
Buffer<uint4> skin : register(t6);   // 꼭짓점마다 뼈 넷, 가중치 넷

Texture2D baseMap : register(t0);
Texture2D detailMap : register(t1);
Texture2D cloudTransmission : register(t4);
Texture2D<float> roadDistance : register(t7); // 길 중심까지의 거리(1 = 0.9칸)
Texture2D<float> roadGrid : register(t9);     // 지도 한 칸마다 길 1, 갈 수 있는 땅 0.5, 못 가는 곳 0
Texture2D actorSpecular : register(t2);       // 장수: 반사색과 거칠기
Texture2D<float> actorShade : register(t3);   // 장수: 그늘
Texture2D roadGround : register(t8);          // 길바닥 흙, 알파는 풀밭 잔무늬(0.5 가 보통)
SamplerState mapSampler : register(s0);

struct VertexInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
    float4 world0 : WORLD0;
    float4 world1 : WORLD1;
    float4 world2 : WORLD2;
};

struct VertexOutput
{
    float4 position : SV_Position;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
    float3 world : TEXCOORD1;
};

float3x4 poseAt(uint4 bones, float4 weights, uint frame)
{
    float3x4 m = 0;
    [unroll] for (uint k = 0; k < 4; ++k) {
        uint at = (frame * (uint)meshKind.y + bones[k]) * 3;
        m += weights[k] * float3x4(poses[at], poses[at + 1], poses[at + 2]);
    }
    return m;
}

// 되풀이되는 동작(first 장부터 count 장)의 time 째 장을 사이까지 이어서 읽는다.
float3x4 poseBetween(uint4 bones, float4 weights, uint first, uint count, float time)
{
    uint frame = (uint)time % count;
    float3x4 a = poseAt(bones, weights, first + frame), b = poseAt(bones, weights, first + (frame + 1) % count);
    return a + (b - a) * frac(time);
}

VertexOutput vertex(VertexInput input, uint id : SV_VertexID)
{
    float4 local = float4(input.position, 1);
    float3 world = float3(dot(input.world0, local), dot(input.world1, local), dot(input.world2, local));
    VertexOutput output;
    if(meshKind.x > 0.5){
        uint4 bones=skin[id*2];
        float4 weights=skin[id*2+1]/65535.0;
        float3x4 pose=poseBetween(bones,weights,meshKind.z,meshKind.w,motion.y);
        if(motion.z>0)pose+=(poseBetween(bones,weights,0,meshKind.z,motion.x)-pose)*motion.z;
        float3 p=mul(pose,float4(input.position,1)), n=mul((float3x3)pose,input.normal);
        p.x=-p.x; n.x=-n.x; // 모델은 Y 가 위라 동서를 뒤집어야 거울상이 안 된다.
        float c=cos(actor.w),s=sin(actor.w);
        world=actor.xyz+0.0068*float3(c*p.x+s*p.z,c*p.z-s*p.x,p.y);
        if(sun.w>.5)world.z+=.018+(meshKind.x<2.5?.16:0); // 수면 상승분과 탑승자의 갑판 높이
        output.position=mul(viewProjection,float4(world,1));
        if(meshKind.x>2.5 && sun.w<.5)output.position=float4(2,2,2,1); // 배는 강 위에서만 보인다.
        output.world=world;
        output.normal=normalize(float3(c*n.x+s*n.z,c*n.z-s*n.x,n.y));
        output.uv=input.uv;
        return output;
    }
    output.position = mul(viewProjection, float4(world, 1));
    output.world=world;
    output.position.xy = (output.position.xy - view.xy) * view.z;
    // Transform normals by the inverse transpose, including mirrored instances.
    float3 cofactor0 = cross(input.world1.xyz, input.world2.xyz);
    float3 cofactor1 = cross(input.world2.xyz, input.world0.xyz);
    float3 cofactor2 = cross(input.world0.xyz, input.world1.xyz);
    float3 transformed = float3(dot(cofactor0, input.normal), dot(cofactor1, input.normal),
                                dot(cofactor2, input.normal));
    float orientation = dot(input.world0.xyz, cofactor0) < 0 ? -1.0 : 1.0;
    output.normal = transformed * (orientation * rsqrt(max(dot(transformed, transformed), 1e-30)));
    output.uv = input.uv;
    return output;
}

// 구름이 햇빛을 거의 다 통과시켜 그림자가 안 보인다. 전장처럼 얼룩진 그늘이 지게 대비를 키운다.
float cloudShade(float transmission) { return lerp(.58, 1, smoothstep(.87, .95, transmission)); }

// 지면, 지붕과 산등성이에 같은 적설 분포를 쓴다.
float snowCover(float latitude, float detail, float broad)
{
    return .10 * smoothstep(190, 305, latitude)
         + .83 * smoothstep(295, 395, latitude + 55 * broad + 28 * detail);
}

float3 ground(float3 base, float2 at, float2 uv)
{
    float detail = roadGround.Sample(mapSampler, at * .45).a - .5;
    float broad = roadGround.Sample(mapSampler, at * .11 + .37).a - .5;
    base *= 1 + .55 * detail + .3 * broad;
    // 남쪽에서 북쪽으로 서서히 바뀌도록 길을 그리기 전에 풀밭만 물들인다.
    float north = smoothstep(205, 375, at.y);
    float tone = dot(base, float3(.213, .715, .072));
    if (motion.w == 1)
        base = lerp(base, tone * float3(.88, 1.25, .60) + float3(.05,.07,.025), .62);
    else if (motion.w == 3)
        base = lerp(base, tone * float3(1.35, 1.02, .57), (.34 + .49 * north) * saturate(.88 + broad));
    else if (motion.w == 4) {
        float frost = smoothstep(190, 305, at.y);
        base = lerp(base, tone * float3(1.05, 1.01, .92), .22 + .65 * frost);
        float ice = .66 + .37 * tone + .12 * detail + .08 * broad;
        base = lerp(base, ice * float3(.91,.97,1), snowCover(at.y, detail, broad));
    }
#ifdef ROAD_ATLAS
    float d = roadSample(uv) * .9 + detail * .10 + broad * .10;
#else
    float d = roadDistance.Sample(mapSampler, uv) * .9 + detail * .10 + broad * .10;
#endif
    float soft = max(fwidth(d), .02);
    float shoulder = 1 - smoothstep(.20 - soft, .38 + soft, d);
    float bed = 1 - smoothstep(.17 - soft, .21 + soft, d);
    float3 dirt = roadGround.Sample(mapSampler, at * .7).rgb * float3(1.40, 1.48, 1.46);
    float ruts = exp(-pow((d - .085) / .03, 2)) * saturate(1 - soft * 12);
    base = lerp(base, lerp(base, dirt, .3), shoulder * .6);
    return lerp(base, lerp(base, dirt, lerp(.62, .85, saturate(soft * 8 - .3))) * (1 - .12 * ruts), bed);
}

// 갈 수 있는 칸의 격자. 길이 지나는 칸을 또렷하게, 나머지 땅은 옅게, 수풀에는 그리지 않는다.
float3 squares(float3 base, float2 at)
{
    float2 width = max(fwidth(at), 1e-4), cell = floor(at), inside = at - cell;
    float state = roadGrid.Load(int3(cell, 0));
    float2 edge = min(inside, 1 - inside) / width;
    float border = 1 - smoothstep(.6, 1.6, min(edge.x, edge.y));
    float near = saturate((1 / max(width.x, width.y) - 5) / 9); // 멀리서는 촘촘해져 지운다.
    float road = step(.75, state), land = step(.25, state) - road;
    float strength = near * (road * (.10 + .42 * border) + land * .13 * border);
    // 눈 위에서는 청회색 선을 쓴다. 길바닥의 금빛과 먼 거리 감쇠는 유지한다.
    float3 gold = lerp(base, float3(.98,.90,.66), strength);
    if (motion.w == 4 && at.y > 295) {
        float snow = smoothstep(295, 350, at.y);
        float3 dark = lerp(gold, float3(.16,.24,.34), near * border * (road * .66 + land * .35));
        return lerp(gold, dark, snow);
    }
    return gold;
}

// 하늘과 땅이 비치는 빛. 거칠수록 흐릿하다.
float3 surroundings(float3 direction, float roughness)
{
    float spread = .12 + .6 * roughness;
    return lerp(float3(.10, .10, .07), float3(.62, .72, .86), smoothstep(-spread, spread, direction.z));
}

float4 actorPixel(VertexOutput input, float direct)
{
    float4 albedo = baseMap.Sample(mapSampler, input.uv);
    clip(albedo.a - .35);
    albedo.rgb = pow(max(albedo.rgb, 0), 1.9);
    float4 gloss = actorSpecular.Sample(mapSampler, input.uv);
    float occlusion = actorShade.Sample(mapSampler, input.uv);
    float roughness = clamp(gloss.a, .12, 1);

    float3 n = normalize(input.normal);
    float3 dx = ddx(input.world), dy = ddy(input.world);
    float2 u = ddx(input.uv), v = ddy(input.uv);
    float3 dp2 = cross(dy, n), dp1 = cross(n, dx);
    float3 t = dp2 * u.x + dp1 * v.x, b = dp2 * u.y + dp1 * v.y;
    float scale = rsqrt(max(1e-16, max(dot(t, t), dot(b, b))));
    float2 bump = detailMap.Sample(mapSampler, input.uv).xy * 2 - 1;
    n = normalize(n * sqrt(saturate(1 - dot(bump, bump))) + scale * (t * bump.x + b * bump.y));

    float3 eye = -normalize(viewProjection[2].xyz), light = normalize(sun.xyz), middle = normalize(eye + light);
    float facing = saturate(dot(n, light)), toEye = saturate(dot(n, eye)) + 1e-3;
    float a2 = pow(roughness, 4), shine = saturate(dot(n, middle));
    float spread = shine * shine * (a2 - 1) + 1;
    float lobe = a2 / (4 * spread * spread * max(.05, lerp(facing, 1, roughness * .5) * lerp(toEye, 1, roughness * .5)));
    float3 fresnel = gloss.rgb + (1 - gloss.rgb) * pow(1 - saturate(dot(eye, middle)), 5);
    float3 edge = gloss.rgb + (1 - gloss.rgb) * pow(1 - saturate(toEye), 5) * (1 - roughness) * (1 - roughness);

    float3 diffuse = albedo.rgb * (surroundings(n, 1) * .75 * occlusion + 1.9 * facing * direct);
    float3 specular = fresnel * min(lobe, 12) * facing * direct * 1.9
        + edge * surroundings(reflect(-eye, n), roughness) * occlusion * 1.1;
    return float4(pow(saturate(diffuse + specular), 1 / 2.2), 1);
}

#ifdef MAP_SECTORS
Texture2DArray<float4> groundPages : register(t11);
Texture2D<uint> groundSlots : register(t12);

float4 sectorColor(float2 uv, float4 coarse)
{
    float2 tile = min(frac(uv) * 16, 15.999999);
    float scale = 8192 * (2 - smoothstep(12,24,960 * length(viewProjection[0].xyz)));
    float2 dx = ddx(uv) * scale, dy = ddy(uv) * scale;
    uint slot = groundSlots.Load(int3(uint2(tile), 0));
    if (!slot) return coarse;
    // 두 단계 모두 이웃 그림을 포함한다. 구역 경계에서 미분은 원래 좌표를 따른다.
    float2 local = (frac(tile) * 512 + 16) / 544;
    float layer = (slot - 1) * 2 + (flags.x - 2);
    float4 fine = groundPages.SampleGrad(mapSampler, float3(local,layer), dx/544,dy/544);
    float footprint = max(length(dx),length(dy));
    return lerp(fine,coarse,saturate(log2(max(2,footprint))-1));
}
#endif

float4 pixel(VertexOutput input) : SV_Target
{
    float direct = motion.w > .5 ? cloudShade(cloudTransmission.SampleLevel(mapSampler,input.world.xy/600,0).r) : 1;
    if (meshKind.x > .5) return actorPixel(input, direct);
    float2 uv = mixing.w == 5 ? float2(input.world.x,570-input.world.y)/600 : input.uv;
    float4 base = flags.x > 0.5 ? baseMap.Sample(mapSampler, uv) : color;
#ifdef MAP_SECTORS
    if (flags.x >= 2 && mixing.w == 5) base = sectorColor(uv, base);
#endif
    if (mixing.w == 5 && motion.w > .5) {
        if (flags.w > 1.5) {
            // 비탈에는 등고선을 따라 바위 결을 넣고, 멀어지면 잔무늬를 걷어낸다.
            float3 p=input.world;
            float2 strata=float2(p.x*.48+p.y*.31,p.z*1.4+p.x*.09-p.y*.12);
            float grain=roadGround.Sample(mapSampler,strata).a-.5;
            float seam=roadGround.Sample(mapSampler,strata*float2(2,4)).a-.5;
            float slope=1-abs(normalize(input.normal).z);
            float exposed=smoothstep(.035,.32,slope+.1*grain)*smoothstep(3,6,p.z);
            float3 rock=dot(base.rgb,float3(.27,.62,.11))*float3(1.14,1.06,.94);
            base.rgb=lerp(base.rgb,rock*saturate(.82+grain*.8+seam*.5)*1.25,exposed);
        }
        base.rgb = squares(ground(base.rgb, input.world.xy, uv), input.world.xy);
    }
    if (flags.z > 0.5)
        clip(base.a - 0.35);
    float3 n = normalize(input.normal);
    bool foliage = mixing.w == 6;
    float3 second = flags.y > 0.5 && !foliage ? detailMap.Sample(mapSampler, input.uv * mixing.yz).rgb : other.rgb;
    if (foliage) {
        float peak=max(base.r,max(base.g,base.b));
        base.rgb=max(0,lerp(peak.xxx,base.rgb,mixing.y))*pow(max(mixing.z,0),1.0/2.4);
        if (flags.y > .5) {
            float3 dx=ddx(input.world), dy=ddy(input.world);
            float2 u=ddx(input.uv), v=ddy(input.uv);
            float3 dp2=cross(dy,n), dp1=cross(n,dx);
            float3 t=dp2*u.x+dp1*v.x, b=dp2*u.y+dp1*v.y;
            float scale=rsqrt(max(1e-16,max(dot(t,t),dot(b,b))));
            float3 ts=detailMap.Sample(mapSampler,input.uv).xyz*2-1;
            n=normalize(n*ts.z+scale*(t*ts.x-b*ts.y));
        }
    }
    const float3 weights = float3(0.2126, 0.7152, 0.0722);
    float3 mixed = base.rgb;
    if (mixing.w > 3.5)        // 색: 밝기는 바탕, 색조는 둘째
        mixed = dot(base.rgb, weights) + second - dot(second, weights);
    else if (mixing.w > 2.5)   // 소프트 라이트
        mixed = (1 - 2 * second) * base.rgb * base.rgb + 2 * second * base.rgb;
    else if (mixing.w > 1.5)   // 곱하기
        mixed = base.rgb * second;
    else if (mixing.w > 0.5)   // 섞기
        mixed = second;
    float3 surface = saturate(lerp(base.rgb, mixed, mixing.x));
    // 위를 향한 지붕과 바위에만 적설을 얹어 벽면과 처마 아래의 색을 남긴다.
    if (motion.w == 4 && mixing.w < 5 && flags.z < .5 && n.z > .20) {
        float detail = roadGround.SampleLevel(mapSampler, input.world.xy * .45, 0).a - .5;
        float broad = roadGround.SampleLevel(mapSampler, input.world.xy * .11 + .37, 0).a - .5;
        float cover = snowCover(input.world.y, detail, broad) * smoothstep(.20, .81, n.z + detail * .24);
        float relief = dot(surface, float3(.213,.715,.072));
        surface = lerp(surface, float3(.91,.97,1) * (.64 + .36 * relief + .1 * detail), cover);
    }

    float facing = dot(n, sun.xyz);
    float light = flags.z > 0.5 ? 0.5 + 0.5 * abs(facing) : saturate(facing);
    if (flags.w == 3) {
        // 전장 성의 원본 색에 하늘빛과 비스듬한 햇빛을 더한다. 눈과 밝은 회벽은 색이 날아가지 않게 한다.
        float3 key = normalize(float3(.78,.22,.62));
        float nl = dot(n,key);
        float diffuse = flags.z > .5 ? .45 + .55 * abs(nl) : saturate(nl);
        float sky = .83 + .21 * n.z;
        float3 irradiance = sky * float3(1.04,1,.94) + diffuse * direct * float3(2.05,1.81,1.49);
        // 성벽 안쪽과 처마 밑에는 지면에서 반사된 빛을 더한다.
        // 구름이 직사광을 가릴 때도 돌과 기와의 색 차이를 남긴다.
        float3 stone = pow(surface,.87);
        float3 lit = stone * irradiance;
        float fill = (1 - smoothstep(.12, .72, dot(lit, weights))) * (.36 + .25 * (1 - direct));
        lit += stone * fill * float3(1.02, 1, .96);
        float3 excess = max(lit-.72,0);
        return float4(min(lit,.72)+excess/(1+excess/.28),1);
    }
    float3 rgb=surface*(0.45+0.75*light*direct);
    return float4(rgb,1);
}
