#version 330 core

layout(location = 0) in vec4 inPosition;
layout(location = 1) in vec2 inTexcoord;

out vec2 vTexcoord;

void main()
{
    gl_Position = inPosition;
    vTexcoord = inTexcoord;
}
