#version 330 core

layout(std140) uniform PS_CBUFFER
{
    vec3 m_lightDirection;
    vec3 m_cameraPosition;
};

in vec2 vTexcoord;

uniform sampler2D textureAlbedo;
uniform sampler2D textureNormal;

layout(location = 0) out vec4 outColor;

void main()
{
    vec4 albedo = texture(textureAlbedo, vTexcoord);
    vec4 normalSample = texture(textureNormal, vTexcoord);

    if (albedo.a == 0.0)
        discard;

    float nDotL = clamp(
        dot(normalize(m_lightDirection), vec3(normalSample.xyz)),
        0.0,
        1.0
    );

    vec3 finalColor = albedo.rgb * (nDotL + 0.1);
    outColor = vec4(finalColor, albedo.a);
}
