//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "SceneSharedResources.h"
#include "MaterialSharedResources.h"

cbuffer CBUFFER_SCENE : register(b0)
{
	TScenePixelShaderData sceneData;
};

cbuffer CBUFFER_OBJECT : register(b1)
{
  TMaterialPixelShaderData material;
};
