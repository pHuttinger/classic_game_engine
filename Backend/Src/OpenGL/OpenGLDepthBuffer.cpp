#include "../../Inc/OpenGL/OpenGLDepthBuffer.h"

namespace cge::rhi::opengl
{
CDepthBuffer::CDepthBuffer(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CDepthBuffer::~CDepthBuffer()
{
  if (m_framebuffer != 0) gl::DeleteFramebuffers(1, &m_framebuffer);
  if (m_texture != 0) gl::DeleteTextures(1, &m_texture);
}

TResult CDepthBuffer::Initialize(const TDepthBufferCreateInfo& info)
{
  m_width = info.m_width;
  m_height = info.m_height;

  gl::GenTextures(1, &m_texture);
  gl::BindTexture(gl::TEXTURE_2D, m_texture);
  gl::TexImage2D(gl::TEXTURE_2D, 0, gl::DEPTH24_STENCIL8, m_width, m_height, 0,
                 gl::DEPTH_STENCIL, gl::UNSIGNED_INT_24_8, nullptr);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MIN_FILTER, gl::LINEAR);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MAG_FILTER, gl::LINEAR);

  gl::GenFramebuffers(1, &m_framebuffer);
  gl::BindFramebuffer(gl::FRAMEBUFFER, m_framebuffer);
  gl::FramebufferTexture2D(gl::FRAMEBUFFER, gl::DEPTH_STENCIL_ATTACHMENT,
                           gl::TEXTURE_2D, m_texture, 0);
  gl::DrawBuffer(gl::NONE);
  gl::ReadBuffer(gl::NONE);
  const bool complete = gl::CheckFramebufferStatus(gl::FRAMEBUFFER) == gl::FRAMEBUFFER_COMPLETE;
  gl::BindFramebuffer(gl::FRAMEBUFFER, 0);

  if (!complete)
    return TResult::Error("OpenGL: depth-only framebuffer is incomplete.");

  return TResult::Okay();
}

void CDepthBuffer::Clear()
{
  gl::BindFramebuffer(gl::FRAMEBUFFER, m_framebuffer);
  gl::Viewport(0, 0, m_width, m_height);
  glClearDepth(1.0);
  gl::Clear(gl::DEPTH_BUFFER_BIT | gl::STENCIL_BUFFER_BIT);
  gl::BindFramebuffer(gl::FRAMEBUFFER, 0);
}
}
