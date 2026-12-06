//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/DX11/DX11Instance.h"
#include "../Inc/OpenGL/OpenGLInstance.h"

namespace cge::rhi
{
//---------------------------------------------------
// CreateInstance - Helper - Function
//---------------------------------------------------
template <typename TInstance>
static TResult CreateInstance(const TCreateInfo& createInfo, std::unique_ptr<IInstance>& pInstance)
{
  pInstance = std::make_unique<TInstance>();
  return pInstance->Create(createInfo);
}

//---------------------------------------------------
// CreateInstance - Function
//---------------------------------------------------
TResult CreateInstance(const TCreateInfo& createInfo, std::unique_ptr<IInstance>& pInstance)
{
  switch (createInfo.m_backend)
  {
    case EBackend::DX11  : return CreateInstance<dx11::CInstance>(createInfo, pInstance);
    case EBackend::OpenGL: return CreateInstance<opengl::CInstance>(createInfo, pInstance);
  }

  return TResult::Error("invalid 'lpe::rhi::EBackend'!");
}
}