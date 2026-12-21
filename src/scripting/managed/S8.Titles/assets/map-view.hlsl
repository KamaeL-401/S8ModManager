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
    float4 cityRay, cityFillRay, citySun, cityFill, cityAmbient;
};

// 전장 조명은 원 단위를 사용한다. 지도 표면은 표시 범위로 환산한다.
float3 sunlight() { return cityRay.w ? citySun.rgb / 1024 : 1; }
float3 skylight(float3 n) {
    if (!cityRay.w) return 1;
    float3 indirect=cityAmbient.rgb + cityFill.rgb*saturate(dot(n,-cityFillRay.xzy));
    return sqrt(indirect / 128);
}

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

// 남만은 남해안보다 북쪽까지 열대 식생이 이어진다. 경계는 지도 좌표로 보간한다.
float tropicalWeight(float2 at)
{
    float limit = 160 + 82 * (1 - smoothstep(150, 245, at.x));
    return 1 - smoothstep(limit, limit + 38, at.y);
}

// 서북의 모래밭만 구분한다. 강변의 녹지와 회색 암석은 원래 계절색을 유지한다.
float desertWeight(float2 at, float3 original)
{
    float northwest = (1 - smoothstep(155, 207, at.x)) * smoothstep(337, 379, at.y);
    return northwest * smoothstep(.008, .065, original.r - original.g)
                     * smoothstep(.04, .14, original.r - original.b);
}

// 지면, 지붕과 산등성이에 같은 적설 분포를 쓴다.
float snowCover(float latitude, float detail, float broad)
{
    return .10 * smoothstep(190, 305, latitude)
         + .83 * smoothstep(295, 395, latitude + 55 * broad + 28 * detail);
}

// 지표와 풀 포기가 공유하는 습도 분포. 지도 칸이나 반복 무늬에 경계가 맞물리지 않게 한다.
float terrainVariation(float2 p)
{
    float2 cell = floor(p);
    float2 t = frac(p);
    t = t*t*(3-2*t);
    float4 h = frac((cell.x+float4(0,1,0,1))*.1031 + (cell.y+float4(0,0,1,1))*.11369);
    h = h*(h+33.33);
    h = frac(h*(h+h));
    return lerp(lerp(h.x,h.y,t.x),lerp(h.z,h.w,t.x),t.y)-.5;
}

float habitat(float2 at)
{
    float2 p = float2(.81*at.x-.59*at.y,.59*at.x+.81*at.y);
    return terrainVariation(p*float2(.19,.32)) + .45*terrainVariation(at*.74);
}

// 고지대에는 눈이 더 남고 낮고 햇볕 드는 땅에는 해빙 자리가 넓게 생긴다.
float winterDepth(float3 p, float region, float patch)
{
    float bank = terrainVariation(p.xy*float2(.38,.21)+7.36);
    return .67*region + .24*smoothstep(.6,5,p.z) + .62*bank + .41*patch;
}

#ifdef TERRAIN_NORMALS
// 같은 좌표, 같은 축소 단계에서 바탕색과 기울기를 읽는다. 배열 순서는 Bake-Terrain.ps1과 같다.
Texture2DArray<float4> terrainMaterials : register(t13);
struct GroundSample {
    float3 rgb;
    float2 slope;
};

GroundSample materialAt(float2 uv, float layer)
{
    GroundSample m;
    m.rgb = terrainMaterials.Sample(mapSampler, float3(uv, layer)).rgb;
    m.slope = terrainMaterials.Sample(mapSampler, float3(uv, layer + 12)).rg * 2 - 1;
    return m;
}

// 절벽의 수직면에도 층리가 이어지도록 세 평면에 투영하고 각각의 기울기를 월드 좌표로 되돌린다.
float3 bedrock(float3 pos, float3 n, out float3 relief)
{
    float3 w = n*n;
    w *= w;
    w /= w.x+w.y+w.z;
    GroundSample x = materialAt(pos.yz, 6);
    GroundSample y = materialAt(pos.xz, 6);
    GroundSample z = materialAt(pos.xy, 6);
    relief = w.x*float3(0,x.slope) + w.y*float3(y.slope.x,0,y.slope.y) + w.z*float3(z.slope,0);
    return (w.x*x.rgb + w.y*y.rgb + w.z*z.rgb) * float3(.88,.98,1.14);
}

float3 paintedGround(float3 original, float3 p, float desert, float road, float detail, float broad, inout float3 n)
{
    float tropical = tropicalWeight(p.xy);
    float2 at = p.xy;
    float patch = habitat(at);
    float2 warp = terrainMaterials.SampleLevel(mapSampler, float3(at*.038,16), 4).rg - .5;
    float2 uv = at + .34*warp;
    GroundSample soil = materialAt(uv*.39, 4);
    GroundSample path = materialAt(at*.63, 5);
    GroundSample dry = materialAt(uv*.53+.13, 10);
    GroundSample turf = materialAt(uv*.72, 8);
    GroundSample herb = materialAt(uv*.91+.47, 9);
    GroundSample moss = materialAt(uv*.44+.32, 11);
    GroundSample field = materialAt(uv*.61, motion.w-1);
    float3 stoneSlope;
    float3 stone = bedrock(p*.31, n, stoneSlope);
    float green = original.g-original.r;
    float value = dot(original,float3(.213,.715,.072));
    float steep = smoothstep(.028,.28,1-abs(n.z)+.12*detail)*smoothstep(1,5,p.z);
    float bare = 1-smoothstep(.012,.057,original.g-original.b);
    float rough = .48*(soil.rgb.g-.37)+.32*(dry.rgb.g-.37)+.16*detail+.16*broad;
    float damp = patch + .74*rough + .24*tropical;
    // 원래 지도의 황토와 녹지를 먼저 나눈다. 시든 풀과 흙은 녹지 밖에서도 서로 섞인다.
    float greenLand = smoothstep(-.024,.047,green+.046*damp);
    float cover = smoothstep(-.27,.17,damp+green*4+.044-.32*road);
    float fresh = smoothstep(.12,.78,greenLand+.65*damp-.08);
    float grove = smoothstep(.46,.97,greenLand+.43*damp-.5*(value-.17));
    float rubble = smoothstep(.11,.44,terrainVariation(at*.42+.59)-.42*patch+rough);
    float3 earth = soil.rgb*float3(.85,.94,1.06);
    float3 gravel = lerp(path.rgb*float3(.73,.79,.84),stone,.48);
    float3 pigment = lerp(earth,gravel,rubble*.76);
    float3 bump = lerp(float3(soil.slope,0),lerp(float3(path.slope,0),stoneSlope,.48),rubble*.76);

    // 평지에 깔린 마른 풀, 짧은 풀, 숲의 넓은 잎을 따로 배치하고 계절 무늬를 섞는다.
    float3 straw = dry.rgb*float3(1.09,1.12,1.05);
    float3 lowGrass = turf.rgb*float3(.95,1.04,1.49);
    float3 leaves = herb.rgb*float3(1.03,1.15,1.29);
    float3 herbColor = lerp(lowGrass,leaves,grove);
    float2 herbSlope = lerp(turf.slope,herb.slope,grove);
    float3 seasonal = field.rgb;
    float foliage = .34+.21*greenLand;
    if (motion.w==1) {
        seasonal *= float3(.86,1.15,.96);
        straw *= float3(.99,1.04,.96);
    } else if (motion.w==2) {
        seasonal *= float3(.91,1.04,1.22);
    } else if (motion.w==3) {
        straw *= float3(1.12,1.02,.85);
        fresh *= lerp(.37,1,tropical);
        foliage += .15;
    } else {
        fresh *= lerp(.09,1,tropical);
        straw *= float3(.96,.93,.96);
        foliage = .20;
    }
    foliage *= (1-.94*tropical);
    float3 plants = lerp(straw,herbColor,fresh);
    float2 plantsSlope = lerp(dry.slope,herbSlope,fresh);
    plants = lerp(plants,seasonal,foliage);
    plantsSlope = lerp(plantsSlope,field.slope,foliage);
    pigment = lerp(pigment,plants,cover);
    bump = lerp(bump,float3(plantsSlope,0),cover);
    float scree = saturate(max(steep,bare*.79)+.43*rubble*(1-cover));
    float lichen = saturate(grove*.66 + .60*damp + .21)*(1-desert)*(1-steep);
    pigment = lerp(pigment,lerp(stone,moss.rgb,lichen),scree);
    bump = lerp(bump,lerp(stoneSlope,float3(moss.slope,0),lichen),scree);
    GroundSample sand = materialAt(at*.147 + .24*warp, 7);
    float dunes = desert*(1-steep);
    pigment = lerp(pigment,sand.rgb*float3(.80,.91,1.04),dunes);
    bump = lerp(bump,float3(sand.slope,0),dunes);
    float3 track = path.rgb * float3(.87,.95,1.04);
    float3 groundColor = lerp(pigment,track,road);
    bump = lerp(bump,float3(path.slope,0),road);
    float3 result = lerp(original,groundColor*(.62+.83*value), .81);
    if (motion.w==4) {
        // 눈 아래의 흙과 풀도 남겨 둔다. 낮은 곳의 젖은 흙에서 잔설을 지나 두꺼운 눈으로 이어진다.
        float region = snowCover(at.y,detail,broad)*(1-tropical)*(1-desert);
        float frost = smoothstep(.08,.42,region);
        float depth = winterDepth(p,region,patch) - .29*steep - .32*road;
        float flakes = (field.rgb.b-.47)*.76 + .46*rough + .18*detail;
        float edge = depth + flakes - .12*cover*(dry.rgb.r-.28);
        float snow = frost*smoothstep(.47,.69,edge);
        float melt = frost*smoothstep(.14,.46,depth+.58*rough)*(1-snow);
        float3 mud = lerp(earth,gravel,rubble*.55)*float3(.66,.65,.73);
        result = lerp(result,mud,melt*(.78-.44*cover));
        result *= 1-.21*melt;
        float3 ice = float3(.72,.765,.823)*(.96+.32*flakes+.12*patch);
        result = lerp(result,ice,snow);
        bump = lerp(bump,float3(field.slope,0)*.44,snow);
    }
    float fade = 1-smoothstep(.085,.30,length(fwidth(at)));
    n = normalize(n+.80*fade*(bump-n*dot(bump,n)));
    return max(.015,result);
}
#endif


float3 ground(float3 base, float3 p, float2 uv, float desert, inout float3 n)
{
    float2 at = p.xy;
    float detail = roadGround.Sample(mapSampler, at * .45).a - .5;
    float broad = roadGround.Sample(mapSampler, at * .11 + .37).a - .5;
#ifdef ROAD_ATLAS
    float d = roadSample(uv) * .9 + detail * .10 + broad * .10;
#else
    float d = roadDistance.Sample(mapSampler, uv) * .9 + detail * .10 + broad * .10;
#endif
    float soft = max(fwidth(d), .02);
    float shoulder = 1 - smoothstep(.20 - soft, .38 + soft, d);
    float bed = 1 - smoothstep(.17 - soft, .21 + soft, d);
    float ruts = exp(-pow(abs(d - .085) / .03, 2)) * saturate(1 - soft * 12);
#ifdef TERRAIN_NORMALS
    float road = lerp(.22*shoulder,.94,bed);
    return paintedGround(base,p,desert,road,detail,broad,n)*(1-.12*ruts);
#else
    base *= 1 + .55 * detail + .3 * broad;
    float tropical = tropicalWeight(at);
    float foliageSeason = (1 - desert) * (1 - .8 * tropical);
    float north = smoothstep(205, 375, at.y);
    float tone = dot(base, float3(.213, .715, .072));
    float3 dirt = roadGround.Sample(mapSampler, at * .7).rgb * float3(1.40, 1.48, 1.46);
    if (motion.w == 1)
        base = lerp(base, tone * float3(.88, 1.25, .60) + float3(.05,.07,.025), .62 * foliageSeason);
    else if (motion.w == 3)
        base = lerp(base, tone * float3(1.35, 1.02, .57), (.34 + .49 * north) * saturate(.88 + broad) * foliageSeason);
    else if (motion.w == 4) {
        float winter = (1 - .75 * desert) * (1 - .85 * tropical);
        float frost = smoothstep(190, 305, at.y);
        base = lerp(base, tone * float3(1.05, 1.01, .92), (.22 + .65 * frost) * winter);
        float ice = .66 + .37 * tone + .12 * detail + .08 * broad;
        base = lerp(base, ice * float3(.91,.97,1), snowCover(at.y, detail, broad) * winter);
    }
    base = lerp(base, lerp(base, dirt, .3), shoulder * .6);
    return lerp(base, lerp(base, dirt, lerp(.62, .85, saturate(soft * 8 - .3))) * (1 - .12 * ruts), bed);
#endif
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

    float3 diffuse = albedo.rgb * (surroundings(n, 1) * .75 * occlusion * skylight(n) + 1.9 * facing * direct * sunlight());
    float3 specular = fresnel * min(lobe, 12) * facing * direct * 1.9 * sunlight()
        + edge * surroundings(reflect(-eye, n), roughness) * occlusion * 1.1;
    return float4(pow(max(0, diffuse + specular), 1 / 2.2), 1);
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
    float transmission = motion.w > .5 ? cloudTransmission.SampleLevel(mapSampler,input.world.xy/600,0).r : 1;
    float direct = cloudShade(transmission);
    if (meshKind.x > .5) return actorPixel(input, direct);
    float2 uv = mixing.w == 5 ? float2(input.world.x,570-input.world.y)/600 : input.uv;
    float4 base = flags.x > 0.5 ? baseMap.Sample(mapSampler, uv) : color;
#ifdef MAP_SECTORS
    if (flags.x >= 2 && mixing.w == 5) base = sectorColor(uv, base);
#endif
    float3 n = normalize(input.normal);
    if (mixing.w == 5 && motion.w > .5) {
        float desert=desertWeight(input.world.xy,base.rgb);
        base.rgb = squares(ground(base.rgb, input.world, uv, desert, n), input.world.xy);
    }
    if (flags.z > 0.5)
        clip(base.a - 0.35);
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
#ifdef TERRAIN_NORMALS
    if (flags.w == 4) {
        float3 relief;
        float3 strata = bedrock(input.world*.39,n,relief);
        float moss = smoothstep(.42,.98,n.z) * smoothstep(.28,.54,strata.g) * (1-desertWeight(input.world.xy,surface));
        strata *= lerp(1,float3(.78,1.02,.68),moss);
        surface = lerp(surface,strata*(.48+dot(surface,weights)),.57);
        n = normalize(n+.77*(relief-n*dot(relief,n)));
    }
#endif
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
    float3 rgb;
    if (flags.w == 3) {
        // 전장 성의 원본 색에 하늘빛과 비스듬한 햇빛을 더한다. 눈과 밝은 회벽은 색이 날아가지 않게 한다.
        float3 key = cityRay.w ? sun.xyz : normalize(float3(.78,.22,.62));
        float nl = dot(n,key);
        float diffuse = flags.z > .5 ? .45 + .55 * abs(nl) : saturate(nl);
        float sky = .83 + .21 * n.z;
        float3 irradiance = cityRay.w ? sky * skylight(n) + diffuse * direct * 2 * sunlight() : sky * float3(1.04,1,.94) + diffuse * direct * float3(2.05,1.81,1.49);
        // 성벽 안쪽과 처마 밑에는 지면에서 반사된 빛을 더한다.
        // 구름이 직사광을 가릴 때도 돌과 기와의 색 차이를 남긴다.
        float3 stone = pow(surface,.87);
        // 바탕색은 표시 색공간이므로 강한 빛을 선형 광량으로 환산할 때 중복 증폭하지 않는다.
        float3 lit = stone * min(irradiance, sqrt(max(0,irradiance)));
        float fill = (1 - smoothstep(.12, .72, dot(lit, weights))) * (.36 + .25 * (1 - direct));
        lit += stone * fill * (cityRay.w ? skylight(n) : float3(1.02, 1, .96));
        rgb=lit;
    } else {
        float3 illumination=0.45*skylight(n)+0.75*light*direct*sunlight();
        rgb=surface*min(illumination,sqrt(max(0,illumination)));
    }
    // 맑음과 흐림에서만 성과 지면의 중간 밝기를 복원한다.
    if (cityRay.w && !cityFillRay.w && (flags.w == 3 || mixing.w == 5)) {
        float value=dot(rgb,weights);
        rgb*=1+.14*smoothstep(.04,.24,value)*(1-smoothstep(.42,.80,value));
    }
    // 지형과 불투명 경관은 구름 사이로 빛이 드는 곳을 더 밝힌다.
    // 밝은 모래와 눈에는 추가 노출을 줄여 표면의 명암을 남긴다.
    if (cityRay.w && !cityFillRay.w && flags.w != 3 && mixing.w <= 5 && flags.z < .5) {
        float sunlit=smoothstep(.70,.985,transmission);
        float headroom=1-smoothstep(.55,.95,max(rgb.r,max(rgb.g,rgb.b)));
        rgb*=1+lerp(.025,.19,sunlit)*headroom;
    }
    return float4(rgb,1);
}
