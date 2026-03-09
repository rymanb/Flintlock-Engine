#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;

void main()
{
	if(color[3] == 0)
	{
		FragColor = texture(texture0, TexCoord);
	}
	else
	{
		FragColor = color;
	}
}