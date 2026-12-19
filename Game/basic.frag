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
		vec4 color = texture(uTexture, vTex);

		if (color.a < 0.1)
		{
			discard;
		}

		FragColor = color;
	}
}