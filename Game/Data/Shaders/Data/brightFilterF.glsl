#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform float cutoff;

void main()
{
  vec4 checkColor = texture(texture0, TexCoord);
  float brightness = (checkColor.r * .2126) + (checkColor.g * 0.7152) + (checkColor.b * .0722);
  if(brightness > cutoff)
  {
    FragColor = checkColor;
  }
}