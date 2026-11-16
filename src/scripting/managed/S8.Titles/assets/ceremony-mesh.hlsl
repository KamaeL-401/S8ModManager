Texture2D<float4> picture : register(t0);
SamplerState linearBorder : register(s0);

cbuffer Motion : register(b0)
{
    float elapsed;
    float part;
    float opacity;
    float padding;
};

struct VertexInput
{
    float2 position : POSITION;
    float2 uv : TEXCOORD0;
};

struct VertexOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float opacity : TEXCOORD1;
    float part : TEXCOORD2;
};

VertexOutput vertex(VertexInput input)
{
    VertexOutput result;
    float2 position = input.position;
    float visibility = opacity;
    float depth = 1.0;
    if (part < 2.0)
    {
        // First the tilted rim sweeps past close to the viewer by rolling about its own normal,
        // then the board pulls back and flips about the horizontal axis to face the viewer.
        float t = saturate((elapsed - 1.05) / 1.42);
        float approach = smoothstep(0.45, 1.0, t);
        float spin = -elapsed * 6.28318530718 / 18.0;
        float sx = sin(spin), cx = cos(spin);
        if (part < 1.0)
            position = float2(position.x * cx - position.y * sx, position.x * sx + position.y * cx);
        else
            position *= 0.34;
        // Measured from the original: the rim rolls at a steady ~4.7 rad/s from the moment it
        // appears, through the flip, and only decays to the idle spin once the board faces the viewer.
        const float rollSpeed = 4.7, flipEnd = 1.59, decay = 0.35;
        float tau = max(elapsed - 0.88, 0.0);
        float rolled = rollSpeed * min(tau, flipEnd);
        rolled += rollSpeed * decay * (1.0 - exp(-max(tau - flipEnd, 0.0) / decay));
        float rollTotal = rollSpeed * (flipEnd + decay);
        float roll = rollTotal - rolled;
        float sr = sin(roll), cr = cos(roll);
        position = float2(position.x * cr - position.y * sr, position.x * sr + position.y * cr);
        // Start on the far side of edge-on (pi - 1.1) so the flip crosses edge-on exactly once.
        float tilt = lerp(3.14159265359 - 1.1, 0.0, approach);
        // The flip axis swings from horizontal to a 45-degree diagonal while the centre descends,
        // so the board turns edge-on near the middle of the screen as in the original.
        float swing = -0.78539816339 * smoothstep(0.30, 0.60, t);
        float2 along = float2(cos(swing), sin(swing));
        float2 across = float2(-along.y, along.x);
        float u = dot(position, along), v = dot(position, across);
        float3 plane = float3(along * u + across * (v * cos(tilt)), v * sin(tilt));
        // Strong perspective: the rim near the bottom swells toward the viewer while it rolls.
        depth = max(0.3, 1.0 - 0.6 * plane.z);
        // The original pulls back continuously from the first frame rather than holding the close-up.
        float scale = lerp(2.6, 1.0, smoothstep(0.0, 0.8, t));
        position = plane.xy * scale;
        position.y += lerp(1.15, 0.0, smoothstep(0.35, 0.65, t)) * depth;
        visibility *= saturate((elapsed - 0.88) / 0.12);
    }
    else
    {
        static const float arrival[8] = { 1, 6, 2, 3, 4, 0, 5, 7 };
        int index = (int)part - 2;
        float phase = saturate((elapsed - 2.30 - arrival[index] * 0.065) / 0.66);
        float distance = pow(1.0 - phase, 3.0) * 1.0;
        float angle = index * 0.78539816339;
        float2 outward = float2(sin(angle), cos(angle));
        float2 tangent = float2(outward.y, -outward.x);
        // Each piece flies in leaning out of the board plane and slightly twisted, then lies flat.
        // It leans about a tangent line at the approximate slot radius, so it lands exactly in place.
        const float slot = 0.6;
        float settle = (1.0 - phase) * (1.0 - phase);
        float lean = settle * 1.25;
        float twist = settle * 0.6;
        float radial = dot(position, outward) - slot;
        float side = dot(position, tangent);
        float2 local = float2(side * cos(twist) - radial * sin(twist), side * sin(twist) + radial * cos(twist));
        float3 piece = float3(tangent * local.x + outward * (slot + local.y * cos(lean)), local.y * sin(lean));
        depth = max(0.3, 1.0 - 0.6 * piece.z);
        position = piece.xy + outward * distance;
        visibility *= saturate(phase * 5.0);
    }
    result.position = float4(position.x * (610.0 / 960.0), position.y * (610.0 / 540.0),
        0.5 * depth, depth);
    result.uv = input.uv;
    result.opacity = visibility;
    result.part = part;
    return result;
}

float4 pixel(VertexOutput input) : SV_TARGET
{
    float4 color = picture.Sample(linearBorder, input.uv);
    if (input.part >= 1.0 && input.part < 2.0)
        color.a *= 1.0 - smoothstep(0.48, 0.5, length(input.uv - 0.5));
    color.a *= input.opacity;
    return color;
}
