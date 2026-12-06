#include "../../Inc/OpenGL/OpenGLPixelShader.h"
#include "OpenGLShaderUtil.h"

namespace cge::rhi::opengl
{
CPixelShader::CPixelShader(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CPixelShader::~CPixelShader()
{
  if (m_shader != 0)
    gl::DeleteShader(m_shader);
}

TResult CPixelShader::Initialize(const TPixelShaderCreateInfo& info)
{
  const std::string filename = detail::WithExtension(m_instance.GetShaderFilename(info.m_shaderName), ".frag");
  return detail::CompileShader(gl::FRAGMENT_SHADER, filename, m_shader);
}
}
