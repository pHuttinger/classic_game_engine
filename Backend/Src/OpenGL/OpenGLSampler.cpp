#include "../../Inc/OpenGL/OpenGLSampler.h"

namespace cge::rhi::opengl
{
CSampler::CSampler(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CSampler::~CSampler()
{
  if (m_sampler != 0)
    gl::DeleteSamplers(1, &m_sampler);
}

TResult CSampler::Initialize()
{
  gl::GenSamplers(1, &m_sampler);
  if (m_sampler == 0)
    return TResult::Error("OpenGL: sampler creation failed.");

  gl::SamplerParameteri(m_sampler, gl::TEXTURE_MIN_FILTER, gl::LINEAR_MIPMAP_LINEAR);
  gl::SamplerParameteri(m_sampler, gl::TEXTURE_MAG_FILTER, gl::LINEAR);
  gl::SamplerParameteri(m_sampler, gl::TEXTURE_WRAP_S, gl::REPEAT);
  gl::SamplerParameteri(m_sampler, gl::TEXTURE_WRAP_T, gl::REPEAT);
  return TResult::Okay();
}
}
