#pragma once
#include "../VertexShader.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CVertexShader final : public IVertexShader
{
public:
  explicit CVertexShader(IInstance& instance);
  ~CVertexShader() override;
  TResult Initialize(const TVertexShaderCreateInfo& createInfo) override;
  gl::GLuint GetShader() const { return m_shader; }

private:
  CInstance& m_instance;
  gl::GLuint m_shader = 0;
};
}
