
#version 330 core

in vec2 vTex;
out vec4 FragColor;

uniform vec2 uPlayerPos;
uniform vec2 uRoomSize;
uniform float uInnerRadius;
uniform float uOuterRadius;
uniform float uTime;

uniform float uDamageFlash;
uniform bool uDamageOnly;

void main()
{
    float flash = clamp(uDamageFlash, 0.0, 1.0);

    if (uDamageOnly)
    {
        vec2 centered = vTex * 2.0 - 1.0;
        float distanceFromCenter = length(centered);

        float edge = smoothstep(0.25, 1.10, distanceFromCenter);
        float alpha = (0.12 + 0.30 * edge) * flash;

        FragColor = vec4(0.70, 0.02, 0.025, alpha);
        return;
    }

    vec2 worldPos;
    worldPos.x = vTex.x * uRoomSize.x;
    worldPos.y = vTex.y * uRoomSize.y;

    vec2 diff = worldPos - uPlayerPos;
    float dist = length(diff);

    float angle = atan(diff.y, diff.x);
    float flicker = 0.15 * sin(uTime * 3.0);
    float wobble = 0.15 * sin(angle * 8.0 + uTime * 2.0);

    float outer = uOuterRadius + flicker + wobble;
    if (outer < uInnerRadius + 0.1)
    {
        outer = uInnerRadius + 0.1;
    }

    float darkness = smoothstep(uInnerRadius, outer, dist);

    vec3 darknessColor = vec3(0.48, 0.005, 0.02) * flash;
    float alpha = darkness + (1.0 - darkness) * 0.32 * flash;

    FragColor = vec4(darknessColor, alpha);
}
