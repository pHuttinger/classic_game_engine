//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Common.h"
#include "FileSystem/ImageLoader.h"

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
// TVec3Key
//----------------------------------------------------
struct TVec3Key final
{
  double m_time     = 0.0f;
  glm::vec3 m_value = glm::vec3(0.0f);
};

//----------------------------------------------------
// TQuatKey
//----------------------------------------------------
struct TQuatKey final
{
  double m_time     = 0.0f;
  glm::quat m_value = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
};

//----------------------------------------------------
// TChannel
//----------------------------------------------------
struct TChannel final
{
  std::string           m_nodeName;
  std::vector<TVec3Key> m_positionKeys;
  std::vector<TVec3Key> m_scalingKeys;
  std::vector<TQuatKey> m_rotationKeys;
};

//----------------------------------------------------
// TAnimation
//----------------------------------------------------
struct TAnimation final
{
  std::string            m_name;
  double                 m_duration = 0.0f;
  double                 m_ticksPerSecond = 0.0f;
  std::vector<TChannel>  m_channels;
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
  glm::mat4               m_globalInverseTransform = glm::mat4(1.0f);
  TBoneMap                m_boneMap;
  TBoneModel*             m_pRootBone              = nullptr;
  std::vector<TAnimation> m_animations;
};

//----------------------------------------------------
// TMaterial
//----------------------------------------------------
struct TMaterial final
{
  glm::vec4 m_baseColor = glm::vec4(0.0f);
  float     m_roughness = 0.5f;
  float     m_metallic  = 0.5f;
  float     m_emissive  = 0.5f;
};

//----------------------------------------------------
// TTexture
//----------------------------------------------------
struct TTexture final
{
  std::string            m_textureName;
  filesystem::TImageData m_data;
};

//----------------------------------------------------
// TMeshModel
//----------------------------------------------------
struct TMeshModel final
{
  EMeshType                           m_meshType = EMeshType::Static;
  TMaterial                           m_material;
  std::vector<TVertexModel>           m_vertices;
  std::vector<uint32_t>               m_indices;
  std::vector<TTexture>               m_textures;
};

//----------------------------------------------------
// TActorModel
//----------------------------------------------------
struct TActorModel final
{
  std::vector<TMeshModel>             m_meshModels;
  std::shared_ptr<TAnimationContext>  m_pAnimationContext;
};
}
