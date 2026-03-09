#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;
in mat4 aInstPos;
in vec2 aInstTexOffset;

out vec2 TexCoord;
out vec4 color;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float farthestZ;
uniform float nearestZ;

uniform float inputZ;

void main()
{
    mat4 newModel = model * aInstPos;
    gl_Position = projection * view * newModel * vec4(aPos, 1.0);
    if(inputZ == 0)
    {
      gl_Position.z = (newModel[3][1] - nearestZ)/(farthestZ - nearestZ);
    }
    else
    {
      gl_Position.z = inputZ;
    }
    TexCoord = aInstTexOffset + aTexCoord;
    color = aColor;
}