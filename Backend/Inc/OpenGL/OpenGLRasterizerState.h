#pragma once
#include "../RasterizerState.h"
#include "OpenGLInstance.h"

namespace cge::rhi::opengl
{
class CRasterizerState final : public IRasterizerState
{
public:
  explicit CRasterizerState(IInstance& instance);
  TResult Initialize(const TRasterizerStateCreateInfo& createInfo) override;
  void Bind() const;

private:
  CInstance& m_instance;
  TRasterizerStateCreateInfo m_createInfo{};
};
}
