//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Renderer.h"

namespace cge::render
{
//----------------------------------------------------
// TFullscreenQuadRenderResources
//----------------------------------------------------
struct TFullscreenQuadRenderResources final
{
  std::unique_ptr<rhi::IVertexShader>     m_pVertexShader;
  std::unique_ptr<rhi::IVertexDescriptor> m_pVertexDescriptor;
  std::unique_ptr<rhi::IBuffer>           m_pVertexBuffer;
  std::unique_ptr<rhi::IBuffer>           m_pIndexBuffer;
  std::unique_ptr<rhi::IRasterizerState>  m_pRasterizerState;
};

//----------------------------------------------------
// TFullscreenQuadVertex
//----------------------------------------------------
struct TFullscreenQuadVertex final
{
  glm::vec2 m_position;
  glm::vec2 m_texcoord;
};

//----------------------------------------------------
// CFullscreenQuad
//----------------------------------------------------
class CFullscreenQuad final
{
public:

  CFullscreenQuad(CRenderer& renderer);

  TResult Initialize();
  void Bind();
  void Present();

private:

  TResult CreateVertexBuffer();
  TResult CreateIndexBuffer();
  TResult CreateVertexShader();
  TResult CreateVertexDescriptor();
  TResult CreateRasterizerState();

  CRenderer&                     m_renderer;
  TFullscreenQuadRenderResources m_renderResources;
};
}
