#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform float bloomValue;

void main()
{
	vec4 originalColor = texture(texture0, TexCoord);
	vec4 highlightColor = texture(texture1, TexCoord);
	FragColor = originalColor + (highlightColor * bloomValue);
}