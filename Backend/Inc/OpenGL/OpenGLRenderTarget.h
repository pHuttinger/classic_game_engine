#pragma once
#include "../RenderTarget.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CRenderTarget final : public IRenderTarget
{
public:
  explicit CRenderTarget(IInstance& instance);
  ~CRenderTarget() override;
  TResult Initialize(const TRenderTargetCreateInfo& createInfo) override;
  void Clear(const glm::vec4& color) override;

  gl::GLuint GetTexture() const { return m_texture; }
  uint16_t GetWidth() const { return m_width; }
  uint16_t GetHeight() const { return m_height; }

private:
  CInstance& m_instance;
  gl::GLuint m_texture = 0;
  gl::GLuint m_framebuffer = 0;
  uint16_t m_width = 0;
  uint16_t m_height = 0;
};
}
