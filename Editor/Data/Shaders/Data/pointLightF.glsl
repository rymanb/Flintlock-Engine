#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;
uniform vec4 Lightcolor = vec4(1.0f, 0.0f, 0.0f, 1.0f);

void main()
{

	if(color.a == 0)
	{
		vec4 resultColor = texture(texture0, TexCoord);

		// the farther the object is from the camera, the darker it is

		FragColor = resultColor * Lightcolor;
	}
	else
	{
		FragColor = color;
	}
}