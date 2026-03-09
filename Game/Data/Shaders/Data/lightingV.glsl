#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;

out vec2 TexCoord;
out vec4 color;
out vec4 position;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;


void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0); 
    TexCoord = gl_Position.xy;
    TexCoord *= vec2(.5f, .5f);
    TexCoord += vec2(.5f, .5f);
    color = aColor;
    position = model * vec4(aPos, 1.0);
}