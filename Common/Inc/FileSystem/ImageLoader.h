//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Common.h"

namespace cge::filesystem
{
//----------------------------------------------------
// TImageData
//----------------------------------------------------
struct TImageData final
{
  void Release() const;

  mutable unsigned char* m_data;

  int m_width    = 0;
  int m_height   = 0;
  int m_channels = 0;
};

//----------------------------------------------------
// TMemoryImageInfo
//----------------------------------------------------
struct TMemoryImageInfo final
{
  void*    m_pData  = nullptr;
  uint32_t m_width  = 0;
};

//----------------------------------------------------
// CImageLoader
//----------------------------------------------------
class CImageLoader final
{
public:

  TResult Load(const std::filesystem::path& filename, TImageData& imageData) const;
  TResult Load(const TMemoryImageInfo& filename, TImageData& imageData) const;
};
}