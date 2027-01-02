//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include <Common/Inc/Blueprint.h>

namespace cge::render
{
class CRenderer;

//TODO: overthink this
using TSamplerInfo = rhi::TSamplerCreateInfo;

//----------------------------------------------------
// TDrawItemCreateInfo
//----------------------------------------------------
struct TDrawItemCreateInfo final
{
  std::string                      m_GeometryPassVertexShaderName;
  std::string                      m_GeometryPassPixelShaderName;
  std::string                      m_ShadowPassVertexShaderName;
  std::string                      m_ShadowPassPixelShaderName;
  std::vector<TVertexAttribute>    m_vertexAttributes;
  TDataHandle                      m_vertexData;
  TDataHandle                      m_indexData;
  size_t                           m_indexCount      = 0U;
  size_t                           m_stride          = 0U;
  ERasterizerState                 m_rasterizerState = ERasterizerState::Solid;
  TSamplerInfo                     m_samplerInfo;
  std::vector<blueprint::TTexture> m_textures;
};

//----------------------------------------------------
// TSharedDrawResources
//----------------------------------------------------
struct TSharedDrawResources final
{
  std::shared_ptr<rhi::IVertexShader>         m_pGeometryPassVertexShader;
  std::shared_ptr<rhi::IPixelShader>          m_pGeometryPassPixelShader;
  std::shared_ptr<rhi::IVertexShader>         m_pShadowPassVertexShader;
  std::shared_ptr<rhi::IPixelShader>          m_pShadowPassPixelShader;
  std::shared_ptr<rhi::IVertexDescriptor>     m_pVertexDescriptor;
  std::shared_ptr<rhi::IRasterizerState>      m_pRasterizerState;
  std::shared_ptr<rhi::ISampler>              m_pSampler;
  std::vector<std::shared_ptr<rhi::ITexture>> m_pTextures;
};

//----------------------------------------------------
// TGeometryBuffer
//----------------------------------------------------
struct TGeometryBuffer final
{
  std::unique_ptr<rhi::IBuffer> m_pVertexBuffer;
  std::unique_ptr<rhi::IBuffer> m_pIndexBuffer;
};

//----------------------------------------------------
// CDrawItem
//----------------------------------------------------
class CDrawItem final
{
friend class CDrawItemFactory;

public:

  CDrawItem(CRenderer& renderer, const TDrawItemCreateInfo& createInfo);

  TResult SetRasterizerState(const ERasterizerState state);

  const std::vector<rhi::ITexture*> GetTextures() const;

  TDrawItemCreateInfo&  GetCreateInfo()          { return m_createInfo;      }
  TGeometryBuffer&      GetGeometryBuffer()      { return m_geometryBuffer;  }
  TSharedDrawResources& GetSharedMeshResources() { return m_sharedResources; }

private:

  CRenderer&           m_renderer;
  TDrawItemCreateInfo  m_createInfo;
  TGeometryBuffer      m_geometryBuffer;
  TSharedDrawResources m_sharedResources;
};

//----------------------------------------------------
// CDrawItemFactory
//----------------------------------------------------
class CDrawItemFactory final
{
public:

  CDrawItemFactory(CRenderer& renderer);

  TResult CreateDrawItem(const TDrawItemCreateInfo& createInfo, std::unique_ptr<CDrawItem>& pMeshData);

private:

  TResult CreateSharedDrawResources(const TDrawItemCreateInfo& createInfo, TSharedDrawResources& sharedResources);
  TResult CreateGeometryBuffer(const TDrawItemCreateInfo& createInfo, TGeometryBuffer& geometryBuffer);

  CRenderer& m_renderer;
};
}