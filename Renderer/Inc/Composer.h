//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include "RenderGraph.h"
#include "../Shader/Composer/ComposerSharedResources.h"

namespace cge::render
{
//----------------------------------------------------
// TComposerRenderResources
//----------------------------------------------------
struct TComposerRenderResources final
{
  std::unique_ptr<rhi::IVertexShader>     m_pVertexShader;
  std::unique_ptr<rhi::IPixelShader>      m_pPixelShader;
  std::unique_ptr<rhi::IVertexDescriptor> m_pVertexDescriptor;
  std::unique_ptr<rhi::IBuffer>           m_pVertexBuffer;
  std::unique_ptr<rhi::IBuffer>           m_pIndexBuffer;
  std::unique_ptr<rhi::ISampler>          m_pSamplerEnvironment;
  std::unique_ptr<rhi::ISampler>          m_pSamplerShadowPass;
  std::unique_ptr<rhi::IRasterizerState>  m_pRasterizerState;
  std::unique_ptr<rhi::IBuffer>           m_pPixelShaderBuffer;
  std::unique_ptr<rhi::ITexture>          m_pTextureEnvironment;

  std::vector<rhi::ISampler*> m_samplers;
};

//----------------------------------------------------
// TComposerVertex
//----------------------------------------------------
struct TComposerVertex final
{
  glm::vec2 m_position;
  glm::vec2 m_texcoord;
};

//----------------------------------------------------
// TComposerInput
//----------------------------------------------------
struct TComposerInput final
{
  std::vector<rhi::IShaderView*> m_channels;
  TComposerPixelShaderData*      m_pPixelShaderData = nullptr;
};

//----------------------------------------------------
// TComposerCreateInfo
//----------------------------------------------------
struct TComposerCreateInfo final
{
  std::filesystem::path m_environmentMapFilename;
};

//----------------------------------------------------
// CComposer
//----------------------------------------------------
class CComposer final
{
public:

  CComposer(CBackend& backend);

  TResult Initialize(const TComposerCreateInfo& createInfo);
  void ComposeFrame(const TComposerInput& input);

private:

  TResult CreateVertexShader();
  TResult CreatePixelShader();
  TResult CreateVertexDescriptor();
  TResult CreateVertexBuffer();
  TResult CreateIndexBuffer();
  TResult CreateSamplerEnvironment();
  TResult CreateSamplerShadowPass();
  TResult CreateRasterizerState();
  TResult CreatePixelShaderBuffer();
  TResult CreateTextureEnvironment(const TComposerCreateInfo& createInfo);

  void UpdatePixelShaderData(const TComposerPixelShaderData& data);

  CBackend& m_backend;
  TComposerRenderResources m_renderResources;
};
}