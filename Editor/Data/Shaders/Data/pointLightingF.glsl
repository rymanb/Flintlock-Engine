#version 430 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;
in vec3 position;

uniform sampler2D samplers;

uniform mat4 model;
uniform mat4 view;
uniform mat4 camera;
uniform mat4 projection;

uniform int lightCount;

uniform float time;

struct Light
{
	vec2 position;
	vec3 color;
	float radius;
};

//uniform float radius = 1.25;

// array buffer in world space
// x and y are the source vertex
// z and w are the destination vertex
layout (std430, binding = 0) buffer VertexBuffer
{
	Light lights[];
};





void main()
{

	vec4 sceneColor = texture(samplers, TexCoord);


	for (int i = 0; i < lightCount; i++)
	{
			vec2 lightPos = lights[i].position;
			lightPos.y = lightPos.y * -1;
			vec3 lightColor = lights[i].color;
			float lightRadius = lights[i].radius;

			// add pulsing effect to the light
			lightRadius += sin(time) * 0.03;

			// based on the pixel position, calculate the distance to the light
			// make it a circle not an oval

			float distanceX = abs((position.x * 2.0) - lightPos.x);
			float distanceY = abs((position.y) - lightPos.y);

			float distance = sqrt(distanceX * distanceX + distanceY * distanceY);


			// if the distance is less than the radius, then we are in the light
			if (distance < lightRadius)
			{
				// light falloff to 0.65 at the edge of the light
				float falloff = 0.5 + (1.0 - distance / lightRadius);

				// apply the falloff to the color
				sceneColor.rgb = sceneColor.rgb * falloff * lightColor;

				FragColor = sceneColor;
			}
	}

}