#version 130
in vec3 a_Position;
in vec3 a_Normal;
in vec2 a_UV;

uniform mat4 u_ProjectionMatrix;
uniform mat4 u_MVMatrix;
uniform mat4 u_VMatrix;
uniform vec4 u_Color;
uniform vec3 u_MaterialAmbient;
uniform vec3 u_MaterialDiffuse;
uniform vec3 u_MaterialSpecular;
uniform float u_MaterialShininess;
uniform float u_AmbientIntensity;
uniform vec3 u_LightPosition[3];
uniform vec3 u_LightIntensity;
uniform int u_LightEnabled[3];
uniform int u_TextureEnabled;
uniform sampler2D u_Texture;

flat out vec4 v_FlatColor;

void main()
{
    vec3 P = vec3(u_MVMatrix * vec4(a_Position, 1.0));
    vec3 N = normalize(mat3(u_MVMatrix) * a_Normal);
    vec3 V = normalize(-P);
    vec3 result = u_MaterialAmbient * u_AmbientIntensity;

    for (int i = 0; i < 3; ++i) {
        if (u_LightEnabled[i] != 0) {
            vec3 LP = vec3(u_VMatrix * vec4(u_LightPosition[i], 1.0));
            vec3 L = normalize(LP - P);
            vec3 R = reflect(-L, N);
            float d = max(length(LP - P), 0.1);
            float attenuation = u_LightIntensity[i] / (1.0 + 0.0005 * d * d);
            float diffuse = max(dot(N, L), 0.0);
            float specular = pow(max(dot(R, V), 0.0), u_MaterialShininess);
            result += attenuation * (u_MaterialDiffuse * diffuse + u_MaterialSpecular * specular);
        }
    }

    vec4 texel = u_TextureEnabled != 0 ? texture(u_Texture, a_UV) : vec4(1.0);
    v_FlatColor = u_Color * texel * vec4(result, 1.0);
    gl_Position = u_ProjectionMatrix * vec4(P, 1.0);
}
