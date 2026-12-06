#include "../../Inc/OpenGL/OpenGLVertexShader.h"
#include "OpenGLShaderUtil.h"

namespace cge::rhi::opengl
{
CVertexShader::CVertexShader(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CVertexShader::~CVertexShader()
{
  if (m_shader != 0)
    gl::DeleteShader(m_shader);
}

TResult CVertexShader::Initialize(const TVertexShaderCreateInfo& info)
{
  const std::string filename = detail::WithExtension(m_instance.GetShaderFilename(info.m_shaderName), ".vert");
  return detail::CompileShader(gl::VERTEX_SHADER, filename, m_shader);
}
}
