//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Common.h>

namespace cge::rhi
{
//----------------------------------------------------
// ESamplerFilter
//----------------------------------------------------
enum class ESamplerFilter : uint32_t
{
  Point,
  Linear,
  Anisotropic,
  Comparison,
};

//----------------------------------------------------
// EComparison
//----------------------------------------------------
enum class EComparison : uint32_t
{
  Always,
  LessEqual
};

//----------------------------------------------------
// TSamplerCreateInfo
//----------------------------------------------------
struct TSamplerCreateInfo final
{
  ESamplerFilter  m_filter     = ESamplerFilter::Anisotropic;
  EComparison     m_comparison = EComparison::Always;
};

//----------------------------------------------------
// ISampler
//----------------------------------------------------
class ISampler
{
public:

  virtual ~ISampler() = default;

  virtual TResult Initialize(const TSamplerCreateInfo& createInfo) = 0;
};
}