//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/RenderPass.h"

namespace cge::render
{
void CPassRegistration::RegisterPass(const std::string& name, rhi::IShaderView* pShaderView)
{
  m_shaderViewNames.push_back(name);
  m_shaderViews.push_back(pShaderView);
}

TResult CPassRegistration::GetShaderView(const std::string& name, rhi::IShaderView*& pShaderView)
{
  for (size_t i = 0; i < m_shaderViewNames.size(); i++)
  {
    if (m_shaderViewNames[i] == name && i < m_shaderViews.size())
    {
      pShaderView = m_shaderViews[i];
      return TResult::Okay();
    }
  }
  return TResult::Error("shaderView : '" + name +"' not found");
}
}