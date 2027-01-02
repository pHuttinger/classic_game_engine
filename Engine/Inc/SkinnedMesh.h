//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "MeshBase.h"

namespace cge
{
constexpr const char* SKINNED_MESH_GP_VS_NAME = "GP_VS_SkinnedMesh";
constexpr const char* SKINNED_MESH_GP_PS_NAME = "GP_PS_SkinnedMesh";
constexpr const char* SKINNED_MESH_SP_VS_NAME = "SP_VS_SkinnedMesh";
constexpr const char* SKINNED_MESH_SP_PS_NAME = "SP_PS_SkinnedMesh";

//----------------------------------------------------
// TSkinnedMeshCreateInfo
//----------------------------------------------------
struct TSkinnedMeshCreateInfo final
{
  std::vector<TVertexSkinnedMesh>  m_vertices;
  std::vector<uint32_t>            m_indices;
  blueprint::TMesh*                m_pBlueprint = nullptr;
  blueprint::TMaterial             m_material;
  std::vector<blueprint::TTexture> m_textures;
};

//----------------------------------------------------
// CSkinnedMesh
//----------------------------------------------------
class CSkinnedMesh : public CMeshBase
{
friend class CActor;
friend class CSceneManager;
friend class CAssetManager;
friend class CAnimator;

public:

  void SetDefaultPose();
  void SetBoneTransforms(const std::vector<glm::mat4>& transforms);

private:

  TResult GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  void UpdateVertexShaderData(render::CShaderData* pShaderData, const glm::mat4& model);
  void SetBoneTransform(const size_t boneIndex, const glm::mat4& transform);

  static std::vector<TVertexAttribute> GetVertexAttributes();

  static std::string GetGeometryPassVertexShaderName() { return SKINNED_MESH_GP_VS_NAME; }
  static std::string GetGeometryPassPixelShaderName () { return SKINNED_MESH_GP_PS_NAME; }
  static std::string GetShadowPassVertexShaderName  () { return SKINNED_MESH_SP_VS_NAME; }
  static std::string GetShadowPassPixelShaderName   () { return SKINNED_MESH_SP_PS_NAME; }
  void SetBlueprint(blueprint::TMesh* pBlueprint) { m_pBlueprint = pBlueprint; }

  blueprint::TMesh*            m_pBlueprint = nullptr;
  TSkinnedMeshVertexShaderData m_vertexShaderData;
};
}