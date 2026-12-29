//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Common.h"
#include "FileSystem/ImageLoader.h"

namespace cge::blueprint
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
// TVertex
//----------------------------------------------------
struct TVertex final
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
  double    m_time  = 0.0f;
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
  double                 m_duration       = 0.0f;
  double                 m_ticksPerSecond = 0.0f;
  std::vector<TChannel>  m_channels;
};

//----------------------------------------------------
// TBone
//----------------------------------------------------
struct TBone final
{
  size_t              m_boneIndex              = 0U;
  glm::mat4           m_offsetMatrix           = glm::mat4(1.0f);
  glm::mat4           m_parentTransform        = glm::mat4(1.0f);
  glm::mat4           m_localTransform         = glm::mat4(1.0f);
  glm::mat4           m_localKeyframeTransform = glm::mat4(1.0f);
  std::vector<TBone*> m_children;
};

//----------------------------------------------------
// TBoneMap
//----------------------------------------------------
using TBoneMap = std::unordered_map<std::string, TBone>;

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
// TMesh
//----------------------------------------------------
struct TMesh final
{
  std::string           m_name;
  EMeshType             m_type = EMeshType::Static;
  TMaterial             m_material;
  std::vector<TVertex>  m_vertices;
  std::vector<uint32_t> m_indices;
  std::vector<TTexture> m_textures;
  std::vector<TBone*>   m_bones;
};

//----------------------------------------------------
// TNode
//----------------------------------------------------
struct TNode final
{
  std::string          m_name;
  std::vector<TMesh*>  m_meshes;
  glm::mat4            m_parentTransform = glm::mat4(1.0f);
  glm::mat4            m_localTransform  = glm::mat4(1.0f);
  std::vector<TNode*>  m_childs;
  TBone*               m_pBone           = nullptr;
};

//----------------------------------------------------
// TNodeStore
//----------------------------------------------------
using TNodeStore = std::vector<std::unique_ptr<TNode>>;

//----------------------------------------------------
// TActor
//----------------------------------------------------
struct TActor final
{
  glm::mat4               m_transform = glm::mat4(1.0f);
  TNodeStore              m_nodeStore;
  TNode*                  m_pRootNode = nullptr;
  TBoneMap                m_boneMap;
  std::vector<TMesh>      m_meshes;
  std::vector<TAnimation> m_animations;
};
}
