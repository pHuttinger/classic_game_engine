//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "MeshBase.h"

namespace cge
{
constexpr const char* STATIC_MESH_GP_VS_NAME = "GP_VS_StaticMesh";
constexpr const char* STATIC_MESH_GP_PS_NAME = "GP_PS_StaticMesh";
constexpr const char* STATIC_MESH_SP_VS_NAME = "SP_VS_StaticMesh";
constexpr const char* STATIC_MESH_SP_PS_NAME = "SP_PS_StaticMesh";

//----------------------------------------------------
// TStaticMeshCreateInfo
//----------------------------------------------------
struct TStaticMeshCreateInfo final
{
  std::vector<TVertexStaticMesh>    m_vertices;
  std::vector<uint32_t>             m_indices;
  blueprint::TMaterial              m_material;
  std::vector<blueprint::TTexture>  m_textures;
};

//----------------------------------------------------
// CStaticMesh
//----------------------------------------------------
class CStaticMesh : public CMeshBase
{
friend class CActor;
friend class CSceneManager;
friend class CAssetManager;

private:

  TResult GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  void UpdateVertexShaderData(render::CShaderData* pShaderData, const glm::mat4& model);

  static std::vector<TVertexAttribute> GetVertexAttributes();

  static std::string GetGeometryPassVertexShaderName() { return STATIC_MESH_GP_VS_NAME; }
  static std::string GetGeometryPassPixelShaderName () { return STATIC_MESH_GP_PS_NAME; }
  static std::string GetShadowPassVertexShaderName  () { return STATIC_MESH_SP_VS_NAME; }
  static std::string GetShadowPassPixelShaderName   () { return STATIC_MESH_SP_PS_NAME; }
};
}