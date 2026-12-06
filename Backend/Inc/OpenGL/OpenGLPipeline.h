#pragma once
#include "../Pipeline.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CVertexDescriptor;
class CVertexShader;
class CPixelShader;

class CPipeline final : public IPipeline
{
public:
  explicit CPipeline(IInstance& instance);
  ~CPipeline() override;

  void Present() override;
  void SetVertexTopology(EVertexTopology topology) override;
  void BindRenderTargets(const std::vector<IRenderTarget*>& renderTargets, IDepthBuffer* depthBuffer) override;
  void BindVertexShader(IVertexShader* vertexShader) override;
  void BindPixelShader(IPixelShader* pixelShader) override;
  void BindPixelShaderResources(const std::vector<IRenderTarget*>& renderTargets) override;
  void BindPixelShaderResources(size_t slot, IBuffer* buffer) override;
  void BindVertexShaderResources(size_t slot, IBuffer* buffer) override;
  void BindSampler(ISampler* sampler) override;
  void BindVertexDescriptor(IVertexDescriptor* vertexDescriptor) override;
  void BindVertexBuffer(IBuffer* vertexBuffer) override;
  void BindIndexBuffer(IBuffer* indexBuffer) override;
  void UpdateBuffer(IBuffer* buffer, const TBufferUpdateInfo& updateInfo) override;
  void BindRasterizerState(IRasterizerState* rasterizerState) override;
  void BindTextures(const std::vector<ITexture*> textures) override;
  void DrawIndexed(uint32_t indexCount) override;

private:
  TResult EnsureProgram();
  void BindProgramResources();

  CInstance& m_instance;
  EVertexTopology m_topology = EVertexTopology::TriangleList;
  CVertexShader* m_vertexShader = nullptr;
  CPixelShader* m_pixelShader = nullptr;
  CVertexDescriptor* m_vertexDescriptor = nullptr;
  gl::GLuint m_program = 0;
  gl::GLuint m_indexBuffer = 0;
  gl::GLuint m_framebuffer = 0;
};
}
