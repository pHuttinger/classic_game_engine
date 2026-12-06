#version 330 core

in vec3 vNormal;
in vec2 vTexcoord;

uniform sampler2D texture1;

layout(location = 0) out vec4 outAlbedo;
layout(location = 1) out vec4 outNormal;

void main()
{
    outAlbedo = texture(texture1, vTexcoord);
    outNormal = vec4(normalize(vNormal), 1.0);
}
