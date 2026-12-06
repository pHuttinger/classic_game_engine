#pragma once
#include "../Sampler.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CSampler final : public ISampler
{
public:
  explicit CSampler(IInstance& instance);
  ~CSampler() override;
  TResult Initialize() override;
  gl::GLuint GetSampler() const { return m_sampler; }

private:
  CInstance& m_instance;
  gl::GLuint m_sampler = 0;
};
}
