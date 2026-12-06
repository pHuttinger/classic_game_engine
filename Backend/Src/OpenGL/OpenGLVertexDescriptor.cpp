#include "../../Inc/OpenGL/OpenGLVertexDescriptor.h"

namespace cge::rhi::opengl
{
namespace
{
size_t GetAttributeSize(EVertexAttributeFormat format)
{
  switch (format)
  {
    case EVertexAttributeFormat::UInt4:  return sizeof(glm::uvec4);
    case EVertexAttributeFormat::Float2: return sizeof(glm::vec2);
    case EVertexAttributeFormat::Float3: return sizeof(glm::vec3);
    case EVertexAttributeFormat::Float4: return sizeof(glm::vec4);
  }
  return 0;
}
}

CVertexDescriptor::CVertexDescriptor(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CVertexDescriptor::~CVertexDescriptor()
{
  if (m_vertexArray != 0)
    gl::DeleteVertexArrays(1, &m_vertexArray);
}

TResult CVertexDescriptor::Initialize(const TVertexDescriptorCreateInfo& info)
{
  if (info.m_vertexAttributeInfos.empty())
    return TResult::Error("OpenGL: vertex descriptor has no attributes.");

  m_attributes = info.m_vertexAttributeInfos;
  gl::GenVertexArrays(1, &m_vertexArray);
  if (m_vertexArray == 0)
    return TResult::Error("OpenGL: VAO creation failed.");

  return TResult::Okay();
}

void CVertexDescriptor::Bind() const
{
  gl::BindVertexArray(m_vertexArray);
}

void CVertexDescriptor::ConfigureVertexBuffer(gl::GLuint buffer, gl::GLsizei stride) const
{
  gl::BindVertexArray(m_vertexArray);
  gl::BindBuffer(gl::ARRAY_BUFFER, buffer);

  size_t offset = 0;
  for (gl::GLuint location = 0; location < m_attributes.size(); ++location)
  {
    const auto format = m_attributes[location].m_format;
    gl::GLint componentCount = 0;
    gl::GLenum componentType = gl::FLOAT;
    const bool integerAttribute = format == EVertexAttributeFormat::UInt4;

    switch (format)
    {
      case EVertexAttributeFormat::UInt4:  componentCount = 4; componentType = gl::UNSIGNED_INT; break;
      case EVertexAttributeFormat::Float2: componentCount = 2; break;
      case EVertexAttributeFormat::Float3: componentCount = 3; break;
      case EVertexAttributeFormat::Float4: componentCount = 4; break;
    }

    gl::EnableVertexAttribArray(location);
    const void* attributeOffset = reinterpret_cast<const void*>(offset);
    if (integerAttribute)
      gl::VertexAttribIPointer(location, componentCount, componentType, stride, attributeOffset);
    else
      gl::VertexAttribPointer(location, componentCount, componentType, GL_FALSE, stride, attributeOffset);

    offset += GetAttributeSize(format);
  }
}
}
