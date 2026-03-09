#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;
uniform float alpha;

void main()
{

	if(color.a == 0)
	{
		vec4 resultColor = texture(texture0, TexCoord);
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

	FragColor.a *= alpha;
}