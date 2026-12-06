#include "../../Inc/OpenGL/OpenGLRenderTarget.h"

namespace cge::rhi::opengl
{
CRenderTarget::CRenderTarget(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CRenderTarget::~CRenderTarget()
{
  if (m_framebuffer != 0) gl::DeleteFramebuffers(1, &m_framebuffer);
  if (m_texture != 0) gl::DeleteTextures(1, &m_texture);
}

TResult CRenderTarget::Initialize(const TRenderTargetCreateInfo& info)
{
  m_width = info.m_width;
  m_height = info.m_height;

  gl::GenTextures(1, &m_texture);
  gl::BindTexture(gl::TEXTURE_2D, m_texture);
  gl::TexImage2D(gl::TEXTURE_2D, 0, gl::RGBA8, m_width, m_height, 0,
                 gl::RGBA, gl::UNSIGNED_BYTE, nullptr);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MIN_FILTER, gl::LINEAR);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MAG_FILTER, gl::LINEAR);

  gl::GenFramebuffers(1, &m_framebuffer);
  gl::BindFramebuffer(gl::FRAMEBUFFER, m_framebuffer);
  gl::FramebufferTexture2D(gl::FRAMEBUFFER, gl::COLOR_ATTACHMENT0,
                           gl::TEXTURE_2D, m_texture, 0);
  const gl::GLenum drawAttachment = gl::COLOR_ATTACHMENT0;
  gl::DrawBuffers(1, &drawAttachment);
  const bool complete = gl::CheckFramebufferStatus(gl::FRAMEBUFFER) == gl::FRAMEBUFFER_COMPLETE;
  gl::BindFramebuffer(gl::FRAMEBUFFER, 0);

  if (!complete)
    return TResult::Error("OpenGL: render-target framebuffer is incomplete.");

  return TResult::Okay();
}

void CRenderTarget::Clear(const glm::vec4& color)
{
  gl::BindFramebuffer(gl::FRAMEBUFFER, m_framebuffer);
  gl::Viewport(0, 0, m_width, m_height);
  gl::ClearColor(color.r, color.g, color.b, color.a);
  gl::Clear(gl::COLOR_BUFFER_BIT);
  gl::BindFramebuffer(gl::FRAMEBUFFER, 0);
}
}
