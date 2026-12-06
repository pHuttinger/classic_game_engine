//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Common.h"

namespace cge
{
constexpr const size_t CGE_NUM_BONE_WEIGHTS = 4U;

//----------------------------------------------------
// EMeshType
//----------------------------------------------------
enum EMeshType
{
  Static,
  Skinned
};

//----------------------------------------------------
// TVertexModel
//----------------------------------------------------
struct TVertexModel final
{
  glm::vec3  m_position    = glm::vec3(0.0f);
  glm::vec3  m_normal      = glm::vec3(0.0f);
  glm::vec2  m_texcoord    = glm::vec2(0.0f);
  glm::uvec4 m_boneIndices = glm::uvec4(0U);
  glm::vec4  m_boneWeights = glm::vec4(0.0f);
};

//----------------------------------------------------s
// TWeight
//----------------------------------------------------
struct TWeight final
{
  size_t m_boneIndex = 0U;
  float  m_weight    = 0.0f;
};

//----------------------------------------------------
// TAnimation
//----------------------------------------------------
struct TAnimation final
{
};

//----------------------------------------------------
// TBoneModel
//----------------------------------------------------
struct TBoneModel final
{
  size_t                   m_boneIndex              = 0U;
  glm::mat4                m_offsetMatrix           = glm::mat4(1.0f);
  glm::mat4                m_parentTransform        = glm::mat4(1.0f);
  glm::mat4                m_localTransform         = glm::mat4(1.0f);
  glm::mat4                m_localKeyframeTransform = glm::mat4(1.0f);
  std::vector<TBoneModel*> m_children;
};

//----------------------------------------------------
// TBoneMap
//----------------------------------------------------
using TBoneMap = std::unordered_map<std::string, TBoneModel>;

//----------------------------------------------------
// TAnimationContext
//----------------------------------------------------
struct TAnimationContext final
{
  glm::mat4   m_globalInverseTransform = glm::mat4(1.0f);
  TBoneMap    m_boneMap;
  TBoneModel* m_pRootBone = nullptr;
};

//----------------------------------------------------
// TMeshModel
//----------------------------------------------------
struct TMeshModel final
{
  EMeshType                          m_meshType = EMeshType::Static;
  std::vector<TVertexModel>          m_vertices;
  std::vector<uint32_t>              m_indices;
  std::vector<std::string>           m_textureNames;
  std::vector<glm::mat4>             m_staticBoneTransforms;
  std::vector<TAnimation>            m_animations;
  std::shared_ptr<TAnimationContext> m_pAnimationContext;
};

//----------------------------------------------------
// TActorModel
//----------------------------------------------------
struct TActorModel final
{
  std::vector<TMeshModel> m_meshModels;
};
}
