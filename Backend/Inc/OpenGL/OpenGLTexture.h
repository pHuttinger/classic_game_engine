#pragma once
#include "../Texture.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CTexture final : public ITexture
{
public:
  explicit CTexture(IInstance& instance);
  ~CTexture() override;
  TResult Initialize(const TTextureCreateInfo& createInfo) override;
  gl::GLuint GetTexture() const { return m_texture; }

private:
  CInstance& m_instance;
  gl::GLuint m_texture = 0;
};
}
