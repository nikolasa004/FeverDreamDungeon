#version 330

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTex;

uniform vec2 uOffset;
uniform vec2 uScale;
uniform vec2 uRoomSize;
uniform float uRotation;

out vec2 vTex;

void main()
{
	vec2 local = (aPos-vec2(0.5))*uScale;
	local*=uRoomSize;

	float c = cos(uRotation);
	float s = sin(uRotation);
	mat2 rotation = mat2(
		c, s,
		-s, c
	);
	local = rotation*local;
	local/=uRoomSize;

	vec2 center = uOffset + uScale*0.5f;

	vec2 position = local+center;
	gl_Position=vec4(position, 0.0, 1.0);

	vTex=aTex;
}