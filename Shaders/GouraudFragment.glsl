#version 130
in vec4 v_Color;
in vec2 v_UV;
uniform int u_TextureEnabled;
uniform sampler2D u_Texture;
out vec4 outColor;

void main()
{
    vec4 texel = u_TextureEnabled != 0 ? texture(u_Texture, v_UV) : vec4(1.0);
    outColor = v_Color * texel;
}
