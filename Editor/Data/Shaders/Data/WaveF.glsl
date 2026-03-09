#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;
uniform float time;

void main()
{

	if(color.a == 0)
	{

		// make the textue wavy based on the x position
		float wave = sin(TexCoord.x * 50.0 + time * 10) * 0.1;
		vec2 texCoord = vec2(TexCoord.x, TexCoord.y + wave);

		vec4 resultColor = texture(texture0, texCoord);

		if(resultColor.a == 0)
		{
			discard;
		}
		if(tintColor.a != 0)
		{
			resultColor *= tintColor;
		}



		FragColor = resultColor;
	}
	else
	{
		FragColor = color;
	}
}