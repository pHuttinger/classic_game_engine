#pragma once

#include "OpenGL.h"
#include "../Instance.h"

namespace cge::rhi::opengl
{
class CInstance final : public IInstance
{
public:
  CInstance() = default;
  ~CInstance() override;

  TResult Create(const TCreateInfo& createInfo) override;
  std::unique_ptr<IPipeline> CreatePipeline() override;

  TResult CreateSurface(const TSurfaceCreateInfo&, std::unique_ptr<ISurface>&) override;
  TResult CreateRenderTarget(const TRenderTargetCreateInfo&, std::unique_ptr<IRenderTarget>&) override;
  TResult CreateDepthBuffer(const TDepthBufferCreateInfo&, std::unique_ptr<IDepthBuffer>&) override;
  TResult CreatePixelShader(const TPixelShaderCreateInfo&, std::unique_ptr<IPixelShader>&) override;
  TResult CreateVertexShader(const TVertexShaderCreateInfo&, std::unique_ptr<IVertexShader>&) override;
  TResult CreateSampler(std::unique_ptr<ISampler>&) override;
  TResult CreateBuffer(const TBufferCreateInfo&, std::unique_ptr<IBuffer>&) override;
  TResult CreateVertexDescriptor(const TVertexDescriptorCreateInfo&, std::unique_ptr<IVertexDescriptor>&) override;
  TResult CreateTexture(const TTextureCreateInfo&, std::unique_ptr<ITexture>&) override;
  TResult CreateRasterizerState(const TRasterizerStateCreateInfo&, std::unique_ptr<IRasterizerState>&) override;

  std::string GetShaderFilename(const std::string& shaderName) override;

  HWND GetWindow() const { return m_hwnd; }
  HDC GetDeviceContext() const { return m_hdc; }
  HGLRC GetContext() const { return m_context; }

private:
  HWND m_hwnd = nullptr;
  HDC m_hdc = nullptr;
  HGLRC m_context = nullptr;
};
}
