#include "ReShade.fxh"

// Resident Evil Village Enhanced - First Light 0.1.0
// Conservative, single-pass image enhancement test.
// No depth access, motion-vector access, or game-memory hooks.

uniform bool EnableBloom <
    ui_label = "Enable Bloom";
    ui_tooltip = "Subtle screen-screen highlight bloom. Keep restrained to avoid washing out fog and interiors.";
> = true;

uniform float BloomStrength <
    ui_label = "Bloom Strength";
    ui_type = "slider";
    ui_min = 0.0; ui_max = 0.45; ui_step = 0.01;
> = 0.12;

uniform float BloomThreshold <
    ui_label = "Bloom Threshold";
    ui_type = "slider";
    ui_min = 0.50; ui_max = 1.80; ui_step = 0.01;
> = 1.05;

uniform bool EnableChromaticAberration <
    ui_label = "Enable Chromatic Aberration";
> = false;

uniform float CAAmount <
    ui_label = "CA Amount";
    ui_type = "slider";
    ui_min = 0.0; ui_max = 2.0; ui_step = 0.01;
> = 0.20;

uniform float CARadius <
    ui_label = "CA Radius";
    ui_type = "slider";
    ui_min = 0.10; ui_max = 2.50; ui_step = 0.01;
> = 1.00;

uniform bool EnableVignette <
    ui_label = "Enable Vignette";
>= true;

uniform float VignetteStrength <
    ui_label = "Vignette Strength";
    ui_type = "slider";
    ui_min = 0.0; ui_max = 0.65; ui_step = 0.01;
> = 0.12;

uniform float VignetteRadius <
    ui_label = "Vignette Radius";
    ui_type = "slider";
    ui_min = 0.30; ui_max = 1.20; ui_step = 0.01;
> = 0.82;

uniform float VignetteSoftness <
    ui_label = "Vignette Softness";
    ui_type = "slider";
    ui_min = 0.10; ui_max = 1.50; ui_step = 0.01;
> = 0.55;

uniform bool EnableColourTuning <
    ui_label = "Enable Colour Tuning";
    ui_tooltip = "Optional restrained contrast and saturation adjustment. Disabled by default to preserve the game's grade.";
>= false;

uniform float Contrast <
    ui_label = "Contrast";
    ui_type = "slider";
    ui_min = 0.80; ui_max = 1.20; ui_step = 0.005;
>= 1.00;

uniform float Saturation <
    ui_label = "Saturation";
    ui_type = "slider";
    ui_min = 0.80; ui_max = 1.20; ui_step = 0.005;
>= 1.00;

texture2D GughechBackBufferTex : COLOR;
sampler2D GughechBackBuffer
{
    Texture = GughechBackBufferTex;
    MinFilter = LINEAR;
    MagFilter = LINEAR;
    AddressU = CLAMP;
    AddressV = CLAMP;
};

float3 SampleScene(float2 uv)
{
    return tex2D(GughechBackBuffer, saturate(uv)).rgb;
}

float3 BrightPass(float3 c)
{
    float luma = dot(c, float3(0.2126, 0.7152, 0.0722));
    float contribution = saturate((luma - BloomThreshold) / max(BloomThreshold, 0.001));
    return c * contribution;
}

float4 PS_GughechVillage(float4 position : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float2 texel = BUFFER_PIXEL_SIZE;
    float3 centre = SampleScene(uv);
    float3 colour = centre;

    if (EnableChromaticAberration && CAAmount > 0.0)
    {
        float2 direction = uv - 0.5;
        float2 offset = direction * texel * (CAAmount * CARadius * 2.0);
        colour.r = SampleScene(uv + offset).r;
        colour.b = SampleScene(uv - offset).b;
    }

    if (EnableBloom && BloomStrength > 0.0)
    {
        float2 stepUV = texel * 2.0;
        float3 bright = BrightPass(centre) * 0.40;
        bright += BrightPass(SampleScene(uv + float2(stepUV.x, 0.0))) * 0.15;
        bright += BrightPass(SampleScene(uv - float2(stepUV.x, 0.0))) * 0.15;
        bright += BrightPass(SampleScene(uv + float2(0.0, stepUV.y))) * 0.15;
        bright += BrightPass(SampleScene(uv - float2(0.0, stepUV.y))) * 0.15;
        colour += bright * BloomStrength;
    }

    if (EnableColourTuning)
    {
        colour = (colour - 0.5) * Contrast + 0.5;
        float luma = dot(colour, float3(0.2126, 0.7152, 0.0722));
        colour = lerp(luma.xxx, colour, Saturation);
    }

    if (EnableVignette && VignetteStrength > 0.0)
    {
        float2 centred = (uv - 0.5) * float2(BUFFER_WIDTH / BUFFER_HEIGHT, 1.0);
        float distanceFromCentre = length(centred);
        float vignette = smoothstep(VignetteRadius, VignetteRadius + max(VignetteSoftness, 0.001), distanceFromCentre);
        colour *= 1.0 - vignette * VignetteStrength;
    }

    return float4(max(colour, 0.0), 1.0);
}

technique Gughech_Village_FirstLight
{
    pass
    {
        VertexShader = PostProcessVS;
        PixelShader = PS_GughechVillage;
    }
}
