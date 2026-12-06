#pragma once
#include "../Buffer.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CBuffer final : public IBuffer
{
public:
  explicit CBuffer(IInstance& instance);
  ~CBuffer() override;
  TResult Initialize(const TBufferCreateInfo& createInfo) override;

  gl::GLuint GetBuffer() const { return m_buffer; }
  gl::GLenum GetTarget() const { return m_target; }
  const TBufferCreateInfo& GetCreateInfo() const { return m_createInfo; }

private:
  CInstance& m_instance;
  TBufferCreateInfo m_createInfo{};
  gl::GLuint m_buffer = 0;
  gl::GLenum m_target = gl::ARRAY_BUFFER;
};
}
