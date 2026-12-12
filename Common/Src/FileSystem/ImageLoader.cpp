//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/FileSystem/ImageLoader.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>

namespace cge::filesystem
{
void TImageData::Release() const
{
  if (m_data != nullptr)
  {
    stbi_image_free(m_data);
    m_data = nullptr;
  }
}

TResult CImageLoader::Load(const std::filesystem::path& filename, TImageData& imageData) const
{
  imageData.m_data = stbi_load(
    filename.generic_string().c_str(),
    &imageData.m_width,
    &imageData.m_height,
    &imageData.m_channels,
    STBI_rgb_alpha
  );

  if (imageData.m_data == nullptr)
  {
    return TResult::Error("Failed to load Texture/Image from file");
  }

  return TResult::Okay();
}

TResult CImageLoader::Load(const TMemoryImageInfo& info, TImageData& imageData) const
{
  imageData.m_data = stbi_load_from_memory(
     reinterpret_cast<const stbi_uc*>(info.m_pData),
     static_cast<int>(info.m_width),
     &imageData.m_width,
     &imageData.m_height,
     &imageData.m_channels,
     STBI_rgb_alpha
  );

  if (imageData.m_data == nullptr)
  {
    return TResult::Error("Failed to load Texture/Image from memory");
  }

  return TResult::Okay();
}
}