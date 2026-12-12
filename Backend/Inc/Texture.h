//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Common.h>
#include <Common/Inc/FileSystem/ImageLoader.h>

namespace cge::rhi
{
//----------------------------------------------------
// TTextureCreateInfo
//----------------------------------------------------
struct TTextureCreateInfo final
{
  std::string            m_textureName;
  filesystem::TImageData m_imageData;
};

//----------------------------------------------------
// TTexture
//----------------------------------------------------
class ITexture
{
public:

  virtual ~ITexture() = default;

  virtual TResult Initialize(const TTextureCreateInfo& createInfo) = 0;
};
}