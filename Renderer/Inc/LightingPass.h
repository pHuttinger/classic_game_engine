//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Renderer.h"
#include "RenderPass.h"
#include "../Shader/LightingPass/LightingPassSharedResources.h"

namespace cge::render
{
//----------------------------------------------------
// TLightingPassRenderResources
//----------------------------------------------------
struct TLightingPassRenderResources final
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
// TLightingPassVertex
//----------------------------------------------------
struct TLightingPassVertex final
{
  glm::vec2 m_position;
  glm::vec2 m_texcoord;
};

//----------------------------------------------------
// TLightingPassInput
//----------------------------------------------------
struct TLightingPassInput final
{
  std::vector<rhi::IShaderView*> m_channels;
  TLightingPassPixelShaderData*  m_pPixelShaderData = nullptr;
};

//----------------------------------------------------
// CLightingPass
//----------------------------------------------------
class CLightingPass final : public IRenderPass
{
public:

  CLightingPass(CRenderer& renderer);

  TResult Initialize(const TLightingPassCreateInfo& createInfo);
  void Execute(const CFrameInput& input) override;

private:

  TResult InitializeShaderViews();
  TResult CreateVertexShader();
  TResult CreatePixelShader();
  TResult CreateVertexDescriptor();
  TResult CreateVertexBuffer();
  TResult CreateIndexBuffer();
  TResult CreateSamplerEnvironment();
  TResult CreateSamplerShadowPass();
  TResult CreateRasterizerState();
  TResult CreatePixelShaderBuffer();
  TResult CreateTextureEnvironment(const TLightingPassCreateInfo& createInfo);

  void UpdatePixelShaderData(const TLightingPassPixelShaderData& data);

  CRenderer&                     m_renderer;
  TLightingPassRenderResources   m_renderResources;
  std::vector<rhi::IShaderView*> m_shaderViews;
};
}