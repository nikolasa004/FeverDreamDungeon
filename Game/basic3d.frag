
#version 330 core

in vec2 vTex;
in vec3 vWorldPos;

out vec4 FragColor;

uniform sampler2D uTexture;
uniform bool uUseTexture;
uniform vec3 uColor;

uniform vec3 uCameraPos;
uniform float uInnerRadius;
uniform float uOuterRadius;
uniform float uLightFactor;
uniform float uTime;

void main()
{
    vec4 color;

    if (uUseTexture)
        color = texture(uTexture, vTex);
    else
        color = vec4(uColor, 1.0);

    if (color.a < 0.1)
        discard;

    vec3 diff = vWorldPos - uCameraPos;
    float distanceToCamera = length(diff);

    float angle = atan(diff.z, diff.x);

    float flicker = 0.25 * sin(uTime * 3.0);
    float wobble = 0.20 * sin(angle * 8.0 + uTime * 2.0);

    float factor = clamp(uLightFactor, 0.0, 1.0);

    float inner = uInnerRadius * factor;
    float outer = (uOuterRadius + flicker + wobble) * factor;
    outer = max(outer, inner + 0.001);

    float light = 1.0 - smoothstep(inner, outer, distanceToCamera);
    light *= factor;

    FragColor = vec4(color.rgb * light, color.a);
}
