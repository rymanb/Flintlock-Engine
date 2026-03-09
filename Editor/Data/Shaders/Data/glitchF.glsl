#version 430 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;


void main()
{

	if(color.a == 0)
	{
		float r = texture(texture0, TexCoord - vec2(.05, 0)).r;
		float g = texture(texture0, TexCoord).g;
		float b = texture(texture0, TexCoord + vec2(.05, 0)).b;
		float a = texture(texture0, TexCoord).a;

		vec4 resultColor = vec4(r, g, b, a);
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