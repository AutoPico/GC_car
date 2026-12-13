#version 130
in vec3 a_Position;
in vec3 a_Normal;
in vec2 a_UV;

uniform mat4 u_ProjectionMatrix;
uniform mat4 u_MVMatrix;
out vec3 v_Position;
out vec3 v_Normal;
out vec2 v_UV;

void main()
{
    vec4 P = u_MVMatrix * vec4(a_Position, 1.0);
    v_Position = P.xyz;
    v_Normal = normalize(mat3(u_MVMatrix) * a_Normal);
    v_UV = a_UV;
    gl_Position = u_ProjectionMatrix * P;
}
