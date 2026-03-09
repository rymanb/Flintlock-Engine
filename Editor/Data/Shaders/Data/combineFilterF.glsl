#version 330 core
out vec4 FragColor;
  
in vec2 TexCoord;
in vec4 color;

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform float bloomValue;
uniform float chromaAberrationValue;
uniform float desaturationValue;
uniform float vignetteIntensity;
uniform vec4 vignetteColor;
uniform float alpha;

#define FXAA_SPAN_MAX 8.0
#define FXAA_REDUCE_MUL   (1.0/FXAA_SPAN_MAX)
#define FXAA_REDUCE_MIN   (1.0/128.0)
#define FXAA_SUBPIX_SHIFT (1.0/4.0)

vec3 FxaaPixelShader( vec4 uv, sampler2D tex, vec2 rcpFrame) {
    
    vec3 rgbNW = textureLod(tex, uv.zw, 0.0).xyz;
    vec3 rgbNE = textureLod(tex, uv.zw + vec2(1,0)*rcpFrame.xy, 0.0).xyz;
    vec3 rgbSW = textureLod(tex, uv.zw + vec2(0,1)*rcpFrame.xy, 0.0).xyz;
    vec3 rgbSE = textureLod(tex, uv.zw + vec2(1,1)*rcpFrame.xy, 0.0).xyz;
    vec3 rgbM  = textureLod(tex, uv.xy, 0.0).xyz;

    vec3 luma = vec3(0.299, 0.587, 0.114);
    float lumaNW = dot(rgbNW, luma);
    float lumaNE = dot(rgbNE, luma);
    float lumaSW = dot(rgbSW, luma);
    float lumaSE = dot(rgbSE, luma);
    float lumaM  = dot(rgbM,  luma);

    float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
    float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));

    vec2 dir;
    dir.x = -((lumaNW + lumaNE) - (lumaSW + lumaSE));
    dir.y =  ((lumaNW + lumaSW) - (lumaNE + lumaSE));

    float dirReduce = max(
        (lumaNW + lumaNE + lumaSW + lumaSE) * (0.25 * FXAA_REDUCE_MUL),
        FXAA_REDUCE_MIN);
    float rcpDirMin = 1.0/(min(abs(dir.x), abs(dir.y)) + dirReduce);
    
    dir = min(vec2( FXAA_SPAN_MAX,  FXAA_SPAN_MAX),
          max(vec2(-FXAA_SPAN_MAX, -FXAA_SPAN_MAX),
          dir * rcpDirMin)) * rcpFrame.xy;

    vec3 rgbA = (1.0/2.0) * (
        textureLod(tex, uv.xy + dir * (1.0/3.0 - 0.5), 0.0).xyz +
        textureLod(tex, uv.xy + dir * (2.0/3.0 - 0.5), 0.0).xyz);
    vec3 rgbB = rgbA * (1.0/2.0) + (1.0/4.0) * (
        textureLod(tex, uv.xy + dir * (0.0/3.0 - 0.5), 0.0).xyz +
        textureLod(tex, uv.xy + dir * (3.0/3.0 - 0.5), 0.0).xyz);
    
    float lumaB = dot(rgbB, luma);

    if((lumaB < lumaMin) || (lumaB > lumaMax)) return rgbA;
    
    return rgbB; 
}

void main()
{

	vec3 resolution = vec3( 1920, 1080, 0);
	vec2 rcpFrame = 1./resolution.xy;
	vec2 uv2 = TexCoord.xy;
	
	float dist = (distance(vec2(.5, .5), TexCoord) / .5) * chromaAberrationValue;

	vec4 uv = vec4( uv2, uv2 - (rcpFrame * (0.5 + FXAA_SUBPIX_SHIFT)));
	vec4 fxaa = vec4(FxaaPixelShader(uv, texture0, 1./resolution.xy), 1);


	float r = fxaa.r - dist;
	float g = fxaa.g;
	float b = fxaa.b + dist;
	float a = fxaa.a;

	if (vignetteIntensity > 0.0)
	{
		vec2 uv = TexCoord;
		uv *= 1.0 - uv.yx;
		float vig = uv.x * uv.y * 15;
		vig = pow(vig, vignetteIntensity / 30);
			
		r = vignetteColor.x - (vignetteColor.x - r) * vig;
		g = vignetteColor.y - (vignetteColor.y - g) * vig;
		b = vignetteColor.z - (vignetteColor.z - b) * vig;
	}

	vec4 originalColor = vec4(r, g, b, a);
	
	float average = float(r + g + b) / 3.0;
	float rMultiplier = average + ((originalColor.r - average) * desaturationValue);
	float gMultiplier = average + ((originalColor.g - average) * desaturationValue);
	float bMultiplier = average + ((originalColor.b - average) * desaturationValue);
	originalColor = vec4(rMultiplier, gMultiplier, bMultiplier, originalColor.a);

	vec4 highlightColor = texture(texture1, TexCoord);

	vec4 col2 = originalColor + (highlightColor * bloomValue);
    col2.a *= alpha;


	//vec4( uv2, uv2 - (rcpFrame * (0.5 + FXAA_SUBPIX_SHIFT)))

	// use fxaa on right half of screen

	FragColor = col2;

}