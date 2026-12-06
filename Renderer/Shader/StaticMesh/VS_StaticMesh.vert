#version 330 core

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inTexcoord;

layout(std140) uniform VS_CBUFFER
{
    mat4 m_mvp;
    mat4 m_model;
};

out vec3 vNormal;
out vec2 vTexcoord;

void main()
{
    // Preserve the original HLSL row-vector multiplication order.
    gl_Position = vec4(inPosition, 1.0) * m_mvp;
    vNormal = inNormal * mat3(m_model);
    vTexcoord = inTexcoord;
}
