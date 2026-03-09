#version 330 core
out vec4 FragColor;
  
in vec4 color;
in vec2 TexCoord;
in vec4 position;

uniform sampler2D texture0;
uniform vec4 lightCoords;
uniform float radius;
uniform bool isAmbience;
uniform float ambience;
uniform vec4 lightColor;

void main()
{
  FragColor = texture(texture0, TexCoord);
  if(!isAmbience)
  {
    float radiusSqr = radius * radius;
    vec4 dist = -lightCoords + position;
    float alpha =  1 - (min(dist.x * dist.x + dist.y * dist.y, radiusSqr) / radiusSqr);
    FragColor *= (lightColor * alpha);
  }
  else
  {
    FragColor *= ambience;
  }
}