#pragma once
#include "../PixelShader.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CPixelShader final : public IPixelShader
{
public:
  explicit CPixelShader(IInstance& instance);
  ~CPixelShader() override;
  TResult Initialize(const TPixelShaderCreateInfo& createInfo) override;
  gl::GLuint GetShader() const { return m_shader; }

private:
  CInstance& m_instance;
  gl::GLuint m_shader = 0;
};
}
