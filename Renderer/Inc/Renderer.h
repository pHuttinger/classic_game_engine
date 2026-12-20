//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include "RenderGraph.h"
#include "LightingPass.h"
#include "ResourceManager.h"
#include "DrawItem.h"
#include "ShaderData.h"

namespace cge::render
{
//----------------------------------------------------
// TRendererCreateInfo
//----------------------------------------------------
struct TRendererCreateInfo final
{
  rhi::TCreateInfo        m_backendCreateInfo;
  TLightingPassCreateInfo m_lightingPassCreateInfo;
};

//----------------------------------------------------
// CRenderer
//----------------------------------------------------
class CRenderer final
{
public:

  CRenderer();

  TResult Initialize(const TRendererCreateInfo& createInfo);
  void RenderFrame(const CFrameInput& input);

  CBackend&         GetBackend()         { return m_backend;         }
  CResourceManager& GetResourceManager() { return m_resourceManager; }
  CDrawItemFactory& GetDrawItemFactory() { return m_drawItemFactory; }
  CRenderGraph&     GetRenderGraph()     { return m_renderGraph;     }

private:

  TResult InitializeRenderGraph(const TRendererCreateInfo& createInfo);

  CBackend         m_backend;
  CRenderGraph     m_renderGraph;
  CResourceManager m_resourceManager;
  CDrawItemFactory m_drawItemFactory;
};
}