#version 430 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform vec4 tintColor;
uniform bool drawDepth;


void main()
{

	if(color.a == 0)
	{
		vec2 uv = TexCoord;
		uv *= 1.0 - uv.yx;
		float vig = uv.x * uv.y * 15.0;
		vig = pow(vig, 0.25);
		
		vec3 tex = texture(texture0, TexCoord).xyz;
		tex.x *= vig;
		tex.y *= vig;
		tex.z *= vig;


		vec4 resultColor = vec4(tex, 1.0);
		if(resultColor.a == 0)
		{
			discard;
		}
		if(tintColor.a != 0)
		{
			resultColor *= tintColor;
		}

		FragColor = resultColor;
	}
	else
	{
		FragColor = color;
	}
}