#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;
uniform vec4 outlineColor;

void main()
{
		vec4 resultColor = texture(texture0, TexCoord);
		if(resultColor.a == 0)
		{
			discard;
		}
		FragColor = outlineColor;
}