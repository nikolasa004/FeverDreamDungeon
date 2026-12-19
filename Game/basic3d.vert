
#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTex;

uniform mat4 uM;
uniform mat4 uV;
uniform mat4 uP;

out vec2 vTex;
out vec3 vWorldPos;

void main()
{
    vec4 worldPos = uM * vec4(aPos, 1.0);

    vWorldPos = worldPos.xyz;
    vTex = aTex;

    gl_Position = uP * uV * worldPos;
}
