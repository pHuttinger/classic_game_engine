//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

//----------------------------------------------------
// C++
//----------------------------------------------------
#ifdef __cplusplus

#include <Common/Inc/Common.h>

#define float2   glm::vec2
#define float3   glm::vec3
#define float4   glm::vec4
#define float4x4 glm::mat4
#define uint     uint32_t

#define FINAL final
#define PADDING(num) float m_padding##num;
#define CPP_ONLY(expr) expr

//----------------------------------------------------
// HLSL
//----------------------------------------------------
#else

#define FINAL
#define PADDING(num)
#define CPP_ONLY(expr)

#endif

