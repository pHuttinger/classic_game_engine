//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Renderer/Inc/Renderer.h>
#include "Camera.h"
#include "Transform.h"
#include <Renderer/Shader/StaticMesh/StaticMeshSharedResources.h>
#include <Renderer/Shader/Common/MaterialSharedResources.h>

namespace cge
{
constexpr const char* STATIC_MESH_VERTEX_SHADER_NAME = "VS_StaticMesh";
constexpr const char* STATIC_MESH_PIXEL_SHADER_NAME = "PS_StaticMesh";

constexpr const float STATIC_MESH_DEFAULT_ROUGHNESS = 0.5f;
constexpr const float STATIC_MESH_DEFAULT_METALLIC = 0.5f;

//----------------------------------------------------
// TStaticMeshCreateInfo
//----------------------------------------------------
struct TStaticMeshCreateInfo final
{
  std::vector<TVertexStaticMesh> m_vertices;
  std::vector<uint32_t>          m_indices;
  std::vector<std::string>       m_textureNames;
};

//----------------------------------------------------
// CStaticMesh
//----------------------------------------------------
class CStaticMesh
{
friend class CActor;
friend class CSceneManager;
friend class CAssetManager;

public:

  CStaticMesh();

  TResult Initialize(render::CRenderer& renderer, const render::TDrawItemCreateInfo& createInfo);
  TResult SetRasterizerState(const ERasterizerState state);

private:

  TResult GetVertexShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  TResult GetMaterialPixelShaderData(render::CRenderer& renderer, std::shared_ptr<render::CShaderData>& pShaderData);
  void UpdateVertexShaderData(render::CShaderData* pShaderData, const CCamera& camera, const glm::mat4& modelMatrix);
  void UpdateMaterialPixelShaderData(render::CShaderData* pShaderData);

  static std::vector<TVertexAttribute> GetVertexAttributes();
  static std::string GetVertexShaderName() { return STATIC_MESH_VERTEX_SHADER_NAME; };
  static std::string GetPixelShaderName () { return STATIC_MESH_PIXEL_SHADER_NAME;  };

  render::CDrawItem* GetDrawItem() const { return m_pDrawItem.get(); };

  std::unique_ptr<render::CDrawItem> m_pDrawItem;
  TMaterialPixelShaderData           m_materialPixelShaderData;
};
}