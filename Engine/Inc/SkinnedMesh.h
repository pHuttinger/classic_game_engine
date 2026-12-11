//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Renderer/Inc/Renderer.h>
#include <Common/Inc/ImportModel.h>
#include "Camera.h"
#include "Transform.h"
#include "Animator.h"
#include <Renderer/Shader/SkinnedMesh/SkinnedMeshSharedResources.h>
#include <Renderer/Shader/Common/MaterialSharedResources.h>

namespace cge
{
constexpr const char* SKINNED_MESH_VERTEX_SHADER_NAME = "VS_SkinnedMesh";
constexpr const char* SKINNED_MESH_PIXEL_SHADER_NAME = "PS_SkinnedMesh";

constexpr const float SKINNED_MESH_DEFAULT_ROUGHNESS = 0.5f;
constexpr const float SKINNED_MESH_DEFAULT_METALLIC = 0.5f;

//----------------------------------------------------
// TSkinnedMeshCreateInfo
//----------------------------------------------------
struct TSkinnedMeshCreateInfo final
{
  std::vector<TVertexSkinnedMesh>    m_vertices;
  std::vector<uint32_t>              m_indices;
  std::vector<std::string>           m_textureNames;
  std::shared_ptr<TAnimationContext> m_pAnimationContext;
};

//----------------------------------------------------
// CSkinnedMesh
//----------------------------------------------------
class CSkinnedMesh
{
friend class CActor;
friend class CSceneManager;
friend class CAssetManager;

public:

  CSkinnedMesh();

  TResult Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo);
  TResult SetRasterizerState(const ERasterizerState state);
  void SetAnimationContext(std::shared_ptr<TAnimationContext> pContext);
  void SetDefaultPose();
  void SetBoneTransform(const size_t boneIndex, const glm::mat4& transform);

  std::shared_ptr<TAnimationContext> GetAnimationContext() const { return m_pAnimationContext; }

private:

  TResult GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  TResult GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  void SetBoneTransforms(const std::vector<glm::mat4>& transforms);
  void UpdateVertexShaderData(render::CShaderData* pShaderData, const CCamera& camera, const glm::mat4& modelMatrix);
  void UpdateMaterialPixelShaderData(render::CShaderData* pShaderData);

  static std::vector<TVertexAttribute> GetVertexAttributes();
  static std::string GetVertexShaderName() { return SKINNED_MESH_VERTEX_SHADER_NAME; };
  static std::string GetPixelShaderName () { return SKINNED_MESH_PIXEL_SHADER_NAME;  };

  render::CDrawItem* GetDrawItem() const { return m_pDrawItem.get(); };

  std::unique_ptr<render::CDrawItem> m_pDrawItem;
  TSkinnedMeshVertexShaderData       m_vertexShaderData;
  TMaterialPixelShaderData           m_materialPixelShaderData;
  std::vector<TAnimation>            m_animations;
  std::shared_ptr<TAnimationContext> m_pAnimationContext;
};
}