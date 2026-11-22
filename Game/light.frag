#version 330 core

in vec2 vTex;
out vec4 FragColor;

uniform vec2 uPlayerPos;
uniform vec2 uRoomSize;
uniform float uInnerRadius;
uniform float uOuterRadius;
uniform float uTime;

void main()
{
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

    FragColor = vec4(0.0, 0.0, 0.0, darkness);
}