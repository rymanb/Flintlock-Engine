#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;

out vec2 TexCoord;
out vec4 color;

uniform vec2 texOffset;
uniform float zCoord;
uniform float zOffset;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float farthestZ;
uniform float nearestZ;

uniform float inputZ;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    if(inputZ == 0)
    {
      gl_Position.z = ((model[3][1] + zOffset) - nearestZ)/(farthestZ - nearestZ) ;
    }
    else
    {
      gl_Position.z = inputZ + zOffset;
    }
    TexCoord = texOffset + aTexCoord;
    color = aColor;
}