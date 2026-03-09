#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;

void main()
{
		vec4 resultColor = texture(texture0, TexCoord);
		if(resultColor.a < .1)
		{
			discard;
		}
		if(tintColor.a != 0)
		{
			resultColor *= tintColor;
		}
		FragColor = resultColor;
}