#pragma once
#include "../DepthBuffer.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CDepthBuffer final : public IDepthBuffer
{
public:
  explicit CDepthBuffer(IInstance& instance);
  ~CDepthBuffer() override;
  TResult Initialize(const TDepthBufferCreateInfo& createInfo) override;
  void Clear() override;
  gl::GLuint GetTexture() const { return m_texture; }

private:
  CInstance& m_instance;
  gl::GLuint m_texture = 0;
  gl::GLuint m_framebuffer = 0;
  uint16_t m_width = 0;
  uint16_t m_height = 0;
};
}
