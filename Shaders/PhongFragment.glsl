#version 130
in vec3 v_Position;
in vec3 v_Normal;
in vec2 v_UV;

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
out vec4 outColor;

void main()
{
    vec3 N = normalize(v_Normal);
    vec3 V = normalize(-v_Position);
    vec3 result = u_MaterialAmbient * u_AmbientIntensity;

    for (int i = 0; i < 3; ++i) {
        if (u_LightEnabled[i] != 0) {
            vec3 LP = vec3(u_VMatrix * vec4(u_LightPosition[i], 1.0));
            vec3 L = normalize(LP - v_Position);
            vec3 R = reflect(-L, N);
            float d = max(length(LP - v_Position), 0.1);
            float attenuation = u_LightIntensity[i] / (1.0 + 0.0005 * d * d);
            float diffuse = max(dot(N, L), 0.0);
            float specular = pow(max(dot(R, V), 0.0), u_MaterialShininess);
            result += attenuation * (u_MaterialDiffuse * diffuse + u_MaterialSpecular * specular);
        }
    }

    vec4 texel = u_TextureEnabled != 0 ? texture(u_Texture, v_UV) : vec4(1.0);
    outColor = u_Color * texel * vec4(result, 1.0);
}
