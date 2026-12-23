//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Blueprint.h>

namespace cge::presets
{
//----------------------------------------------------
// CBox
//----------------------------------------------------
class CBox final
{
public:

  std::vector<blueprint::TVertex> GetVertices() const;
  std::vector<uint32_t> GetIndices() const;
};
}