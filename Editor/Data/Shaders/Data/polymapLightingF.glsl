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
uniform int polymapVertCount = 5;
uniform int lightmapVertCount = 5;
uniform float ambience = 0.65;

struct Data
{
	float origin[2];
	float position[2];
	float color[4];
	float radius;
	int buff;
};

//uniform float radius = 1.25;

// array buffer in world space
// x and y are the source vertex
// z and w are the destination vertex
layout (std430, binding = 0) buffer VertexBuffer
{
	Data vertices[];
};

// another buffer for light cutout
layout (std430, binding = 1) buffer LightBuffer
{
	vec4 lights[];
};

float withinDegrees(vec4 lightAngle, float maxRadian, vec4 pixelWorldPos, vec4 lightWorldPos) {
	vec4 pixelVec = normalize(pixelWorldPos - lightWorldPos);
	if (maxRadian > acos(dot(normalize(lightAngle), pixelVec))) {
		return (maxRadian - acos(dot(normalize(lightAngle), pixelVec))) / maxRadian;
	} else {
		return -1.0;
	}
}


bool pointInside(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y)
{
	float a = (x1 - x) * (y2 - y1) - (x2 - x1) * (y1 - y);
	float b = (x2 - x) * (y3 - y2) - (x3 - x2) * (y2 - y);
	float c = (x3 - x) * (y1 - y3) - (x1 - x3) * (y3 - y);

	return ((a < 0.0f) == (b < 0.0f)) && ((b < 0.0f) == (c < 0.0f));
}
bool near(vec2 a, vec2 b)
{
	return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) < 0.01;
}
void main()
{
	vec4 lightArray[50];
	bool inBox = false;

	float lightBrightness = ambience;
	vec4 sceneColor = texture(samplers, TexCoord);

	float totalIntensity = 0.0;

	FragColor = sceneColor;
	for(int j = 0; j < lightmapVertCount; j+=4)
	{
					vec4 l1 = lights[j];
					vec4 l2 = lights[j + 1];
					vec4 l3 = lights[j + 2];
					vec4 l4 = lights[j + 3];
					if (pointInside(l1.x, -l1.y, l1.z, -l1.w, l2.z, -l2.w, position.x, position.y) ||
						pointInside(l2.x, -l2.y, l2.z, -l2.w, l3.z, -l3.w, position.x, position.y) ||
						pointInside(l3.x, -l3.y, l3.z, -l3.w, l4.z, -l4.w, position.x, position.y) ||
						pointInside(l4.x, -l4.y, l4.z, -l4.w, l1.z, -l1.w, position.x, position.y))
					{
						inBox = false;
						break;
					}
					else
					{
						inBox = true;
						
					}
	}

	float alpha = 0;

	float intensity = 10;

	int lightCount = 0;
	

	bool hit = false;

	vec2 initialPoint = vec2(vertices[0].position[0], vertices[0].position[1]);
	vec2 initialSource = vec2(vertices[0].origin[0], -vertices[0].origin[1]);

	vec4 currColor = vec4(0, 0, 0, 0);
  for(int i = 0; i < polymapVertCount - 1; ++i)
	{



		Data d1 = vertices[i];
		Data d2 = vertices[i + 1];

		vec2 o = vec2(d1.origin[0], d1.origin[1]);
		vec2 o2 = vec2(d2.origin[0], d2.origin[1]);


		vec2 p1 = vec2(d1.position[0], d1.position[1]);
		vec2 p2 = vec2(d2.position[0], d2.position[1]);



		{
			
				if(pointInside(o.x, -o.y, p1.x, -p1.y, p2.x, -p2.y, position.x, position.y))
				{
					if (inBox)
					{
						

						//FragColor = vec4(1, 0, 0, 1);
		


						float dist = distance(position.xy, initialSource);

						float radius = d1.radius;

						if (dist <= radius * 2)
						{
							
							float dropoff = (radius - dist) / radius;

							float newlightBrightness = ((((1.0 - ambience) * dropoff) * 0.5 ) * intensity) + ambience;
							if (newlightBrightness >= 0)
							{

							
								lightArray[lightCount].a = newlightBrightness;	
							
							
								lightBrightness = max(lightBrightness, newlightBrightness);

								hit = true;


							}

						}

						
					}


				}

		if (d2.buff == 1)
		{
				vec4 currColor = vec4(d1.color[0], d1.color[1], d1.color[2], d1.color[3]);

				if (hit)
				{


						
					lightArray[lightCount] = vec4(currColor.xyz, lightArray[lightCount].a);
					lightCount++;
					hit = false;
					
				}

				Data next = vertices[i + 2];
				initialPoint = vec2(next.position[0], next.position[1]);
				initialSource = vec2(next.origin[0], -next.origin[1]);
				i++;
		}
		}
	}


	vec3 blendedColor = vec3(0.0);
	float blendedTotal = 0.0;

	for (int i = 0; i < lightCount; ++i) 
	{
		blendedTotal += lightArray[i].a;
	}

	for (int i = 0; i < lightCount; ++i) 
	{
		blendedColor.r += (lightArray[i].a / blendedTotal) * lightArray[i].r;
		blendedColor.g += (lightArray[i].a / blendedTotal) * lightArray[i].g;
		blendedColor.b += (lightArray[i].a / blendedTotal) * lightArray[i].b;
	}

	if (blendedTotal != 0) {
		FragColor.r *= ((lightBrightness - ambience) * blendedColor.r) + ambience;
		FragColor.g *= ((lightBrightness - ambience) * blendedColor.g) + ambience;
		FragColor.b *= ((lightBrightness - ambience) * blendedColor.b) + ambience;
	} else {
		FragColor.r *= lightBrightness;
		FragColor.g *= lightBrightness;
		FragColor.b *= lightBrightness;
	}
}