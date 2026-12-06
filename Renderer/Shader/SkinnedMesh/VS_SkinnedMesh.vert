#version 330 core

const int CGE_MAX_BONES = 96;

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inTexcoord;
layout(location = 3) in uvec4 inBoneIndices;
layout(location = 4) in vec4 inBoneWeights;

layout(std140) uniform VS_CBUFFER
{
    mat4 m_mvp;
    mat4 m_model;
    mat4 m_bones[CGE_MAX_BONES];
};

out vec3 vNormal;
out vec2 vTexcoord;

void main()
{
    vec4 position = vec4(inPosition, 1.0);

    mat4 skin =
        m_bones[inBoneIndices.x] * inBoneWeights.x +
        m_bones[inBoneIndices.y] * inBoneWeights.y +
        m_bones[inBoneIndices.z] * inBoneWeights.z +
        m_bones[inBoneIndices.w] * inBoneWeights.w;

    vec4 skinnedPosition = skin * position;

    // Mirrors the source HLSL's mixed matrix/vector multiplication order.
    gl_Position = skinnedPosition * m_mvp;
    vNormal = inNormal * mat3(skin * m_model);
    vTexcoord = inTexcoord;
}
