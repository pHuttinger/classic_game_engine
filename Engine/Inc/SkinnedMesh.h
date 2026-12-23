//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Renderer/Inc/Renderer.h>
#include <Common/Inc/Blueprint.h>
#include "Camera.h"
#include "Transform.h"
#include "Animator.h"
#include <Renderer/Shader/Common/SharedResources.h>

namespace cge
{
constexpr const char* SKINNED_MESH_GP_VS_NAME = "GP_VS_SkinnedMesh";
constexpr const char* SKINNED_MESH_GP_PS_NAME = "GP_PS_SkinnedMesh";
constexpr const char* SKINNED_MESH_SP_VS_NAME = "SP_VS_SkinnedMesh";

//----------------------------------------------------
// TSkinnedMeshCreateInfo
//----------------------------------------------------
struct TSkinnedMeshCreateInfo final
{
  std::vector<TVertexSkinnedMesh>               m_vertices;
  std::vector<uint32_t>                         m_indices;
  blueprint::TMaterial                          m_material;
  std::vector<blueprint::TTexture>              m_textures;
  std::shared_ptr<blueprint::TAnimationContext> m_pAnimationContext;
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

  TResult Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo);
  TResult SetRasterizerState(const ERasterizerState state);
  void SetMaterial(const blueprint::TMaterial& material);
  void SetAnimationContext(blueprint::TAnimationContextHandle pContext);
  void SetDefaultPose();
  void SetBoneTransform(const size_t boneIndex, const glm::mat4& transform);

  blueprint::TAnimationContextHandle GetAnimationContext() const { return m_pAnimationContext; }

private:

  TResult GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  TResult GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  void SetBoneTransforms(const std::vector<glm::mat4>& transforms);
  void UpdateVertexShaderData(render::CShaderData* pShaderData, const glm::mat4& model);
  void UpdateMaterialPixelShaderData(render::CShaderData* pShaderData);

  static std::vector<TVertexAttribute> GetVertexAttributes();

  static std::string GetGeometryPassVertexShaderName() { return SKINNED_MESH_GP_VS_NAME; };
  static std::string GetGeometryPassPixelShaderName() { return SKINNED_MESH_GP_PS_NAME; };
  static std::string GetShadowPassVertexShaderName() { return SKINNED_MESH_SP_VS_NAME; }

  render::CDrawItem* GetDrawItem() const { return m_pDrawItem.get(); };

  std::unique_ptr<render::CDrawItem> m_pDrawItem;
  TSkinnedMeshVertexShaderData       m_vertexShaderData;
  TMaterialPixelShaderData           m_materialPixelShaderData;
  std::vector<blueprint::TAnimation> m_animations;
  blueprint::TAnimationContextHandle m_pAnimationContext;
};
}