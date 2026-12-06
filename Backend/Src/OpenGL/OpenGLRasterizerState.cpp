#include "../../Inc/OpenGL/OpenGLRasterizerState.h"

namespace cge::rhi::opengl
{
CRasterizerState::CRasterizerState(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

TResult CRasterizerState::Initialize(const TRasterizerStateCreateInfo& info)
{
  m_createInfo = info;
  return TResult::Okay();
}

void CRasterizerState::Bind() const
{
  gl::PolygonMode(gl::FRONT_AND_BACK,
                  m_createInfo.m_fillMode == EFillMode::Wireframe ? gl::LINE : gl::FILL);

  if (m_createInfo.m_cullMode == ECullMode::None)
  {
    gl::Disable(gl::CULL_FACE);
  }
  else
  {
    gl::Enable(gl::CULL_FACE);
    gl::CullFace(m_createInfo.m_cullMode == ECullMode::Back ? gl::BACK : gl::FRONT);
  }

  gl::FrontFace(m_createInfo.m_frontFace == EFrontFace::Clockwise ? gl::CW : gl::CCW);
}
}
