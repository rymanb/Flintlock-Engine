#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;

void main()
{
	vec4 stencil = texture(texture0, TexCoord);
	FragColor = stencil;
}