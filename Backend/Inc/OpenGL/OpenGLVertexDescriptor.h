#pragma once
#include "../VertexDescriptor.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CVertexDescriptor final : public IVertexDescriptor
{
public:
  explicit CVertexDescriptor(IInstance& instance);
  ~CVertexDescriptor() override;
  TResult Initialize(const TVertexDescriptorCreateInfo& createInfo) override;

  void Bind() const;
  void ConfigureVertexBuffer(gl::GLuint buffer, gl::GLsizei stride) const;

private:
  CInstance& m_instance;
  std::vector<TVertexAttribute> m_attributes;
  gl::GLuint m_vertexArray = 0;
};
}
