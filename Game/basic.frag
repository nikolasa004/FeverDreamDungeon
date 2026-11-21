#version 330

in vec2 vTex;

out vec4 FragColor;

uniform sampler2D uTexture;
uniform bool uUseTexture;
uniform vec3 uColor;

void main()
{
	if(!uUseTexture)
	{
		FragColor=vec4(uColor, 1.0);
	}
	else
	{
		FragColor=texture(uTexture, vTex);
	}
}