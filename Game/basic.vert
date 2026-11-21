#version 330

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTex;

uniform vec2 uOffset;
uniform vec2 uScale;

out vec2 vTex;

void main()
{
	vec2 position = aPos*uScale+uOffset;
	gl_Position=vec4(position, 0.0, 1.0);

	vTex=aTex;
}