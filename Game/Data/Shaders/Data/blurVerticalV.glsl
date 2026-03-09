#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;

out vec2 blurTexCoords[11];
uniform float targetHeight;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vec2 centerTexCoords = aTexCoord;
    float pixelSize = 1.0 / targetHeight;

    for(int i = -5; i <= 5; i++)
    {
      blurTexCoords[i + 5] = centerTexCoords + vec2(0.0f, pixelSize * i);
    }
}