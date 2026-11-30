//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "TestGame.h"

int main()
{
  cge::TInstanceCreateInfo createInfo;
  if (cge::TResult result = cge::CInstance::CreateInfoFromIniFile("./cge.ini", createInfo); result.IsError())
  {
    return -1;
  }

  createInfo.m_pGame = std::make_unique<CTestGame>();

  cge::CInstance instance;
  if (cge::TResult result = instance.Create(createInfo); result.IsError())
  {
    return -1;
  }

  instance.Run();

  return 0;
}