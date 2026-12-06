#pragma once
#include "../Surface.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CSurface final : public ISurface
{
public:
  explicit CSurface(IInstance& instance);
  TResult Initialize(const TSurfaceCreateInfo& createInfo) override;
  void Clear(const glm::vec4& color) override;
  void SetAsRenderTarget() override;
  void SetDefaultViewport() override;
  TSurfaceCreateInfo GetCreateInfo() const override { return m_createInfo; }

private:
  CInstance& m_instance;
  TSurfaceCreateInfo m_createInfo{};
};
}
