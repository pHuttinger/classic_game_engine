//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/RenderPasses/RenderPass.h"

namespace cge::render
{
void CPassRegistration::RegisterPass(const std::string& name, rhi::IShaderView* pShaderView)
{
  m_shaderViews.push_back({ name, pShaderView });
}

TResult CPassRegistration::GetShaderView(const std::string& name, rhi::IShaderView*& pShaderView)
{
  for (size_t i = 0; i < m_shaderViews.size(); i++)
  {
    if (m_shaderViews[i].first == name)
    {
      pShaderView = m_shaderViews[i].second;
      return TResult::Okay();
    }
  }
  return TResult::Error("shaderView : '" + name +"' not found");
}
}