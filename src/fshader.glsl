#version 430

in vec4 fragPos;
in vec4 color;
in vec4 normal;
in vec4 texCoord;

out vec4  fColor;

uniform mat4 mView;
uniform sampler2D tex;

void main() 
{ 
	vec4 baseColor = texture(tex, texCoord.xy);

	vec4 L = normalize(vec4(1, 3, 3, 0));
	float kd = 0.8, ks = 2.0, ka = 0.6, shininess = 50.0;
	vec4 Id = baseColor;
	vec4 Is = vec4(2, 2, 2, 1);
	vec4 Ia = baseColor;

	// ambient
	float ambient = ka;

	// diffuse
	vec3 N = normalize(normal.xyz);
	float diff = kd * clamp(dot(N, L.xyz), 0, 1);

	// specular
	vec3 viewPos = (inverse(mView) * vec4(0, 0, 0, 1)).xyz;
	vec3 V =  normalize(viewPos - fragPos.xyz);
	vec3 R = reflect(-(L.xyz), N);
	float spec = ks * pow(clamp(dot(V, R), 0, 1), shininess);

	fColor = ambient * Ia + diff * Id + spec * Is;;
} 
