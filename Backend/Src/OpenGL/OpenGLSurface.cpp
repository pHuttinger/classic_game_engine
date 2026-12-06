#include "../../Inc/OpenGL/OpenGLSurface.h"

namespace cge::rhi::opengl
{
CSurface::CSurface(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

TResult CSurface::Initialize(const TSurfaceCreateInfo& info)
{
  m_createInfo = info;
  return TResult::Okay();
}

void CSurface::Clear(const glm::vec4& color)
{
  gl::BindFramebuffer(gl::FRAMEBUFFER, 0);
  gl::Viewport(0, 0, m_createInfo.m_width, m_createInfo.m_height);
  gl::ClearColor(color.r, color.g, color.b, color.a);
  glClearDepth(1.0);
  gl::Clear(gl::COLOR_BUFFER_BIT | gl::DEPTH_BUFFER_BIT | gl::STENCIL_BUFFER_BIT);
}

void CSurface::SetAsRenderTarget()
{
  gl::BindFramebuffer(gl::FRAMEBUFFER, 0);
}

void CSurface::SetDefaultViewport()
{
  gl::Viewport(0, 0, m_createInfo.m_width, m_createInfo.m_height);
}
}
