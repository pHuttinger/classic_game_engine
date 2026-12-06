#include "../../Inc/OpenGL/OpenGLBuffer.h"

namespace cge::rhi::opengl
{
CBuffer::CBuffer(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CBuffer::~CBuffer()
{
  if (m_buffer != 0)
    gl::DeleteBuffers(1, &m_buffer);
}

TResult CBuffer::Initialize(const TBufferCreateInfo& createInfo)
{
  if (createInfo.m_size == 0)
    return TResult::Error("OpenGL: cannot create a zero-sized buffer.");

  m_createInfo = createInfo;
  switch (createInfo.m_bufferType)
  {
    case EBufferType::VertexBuffer:   m_target = gl::ARRAY_BUFFER; break;
    case EBufferType::IndexBuffer:    m_target = gl::ELEMENT_ARRAY_BUFFER; break;
    case EBufferType::ConstantBuffer: m_target = gl::UNIFORM_BUFFER; break;
  }

  gl::GenBuffers(1, &m_buffer);
  if (m_buffer == 0)
    return TResult::Error("OpenGL: glGenBuffers failed.");

  gl::BindBuffer(m_target, m_buffer);
  gl::BufferData(m_target,
                 static_cast<gl::GLsizeiptr>(createInfo.m_size),
                 createInfo.m_pData,
                 createInfo.m_usage == EBufferUsage::Dynamic ? gl::DYNAMIC_DRAW : gl::STATIC_DRAW);
  gl::BindBuffer(m_target, 0);
  return TResult::Okay();
}
}
