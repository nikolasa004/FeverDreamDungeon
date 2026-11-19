#version 330

layout(location = 0) in vec2 aPos;

uniform vec2 uOffset;
uniform vec2 uScale;

void main()
{
	vec2 position = aPos*uScale+uOffset;
	gl_Position=vec4(position, 0.0, 1.0);
}