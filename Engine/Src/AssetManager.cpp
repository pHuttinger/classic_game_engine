//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/AssetManager.h"
#include "../Inc/Instance.h"
#include "../Inc/PresetMeshes.h"

namespace cge
{
CAssetManager::CAssetManager(CInstance& instance)
  : m_instance(instance)
{
}

CCamera* CAssetManager::CreateCamera(const TCameraCreateInfo& createInfo)
{
  m_assetStore.m_cameras.push_back(std::make_unique<CCamera>(createInfo));
  return m_assetStore.m_cameras.back().get();
}

void CAssetManager::DestroyCamera(CCamera* pCamera)
{
  auto removeCondition = [pCamera](const std::unique_ptr<CCamera>& c)
  {
    return c.get() == pCamera;
  };

  auto removeIter = std::remove_if
  (
    m_assetStore.m_cameras.begin(),
    m_assetStore.m_cameras.end(),
    removeCondition
  );

  m_assetStore.m_cameras.erase
  (
    removeIter,
    m_assetStore.m_cameras.end()
  );
}

CActor* CAssetManager::CreateEmptyActor()
{
  m_assetStore.m_actors.push_back(std::make_unique<CActor>(m_instance));
  return m_assetStore.m_actors.back().get();
}

TResult CAssetManager::CreateActor(std::unique_ptr<blueprint::TActor> pBlueprint, CActor*& pActor)
{
  pActor = CreateEmptyActor();
  pActor->SetBlueprint(std::move(pBlueprint));

  CGE_TRY(BuildNodeTree(*pActor));

  return TResult::Okay();
}

TResult CAssetManager::BuildNodeTree(CActor& actor)
{
  blueprint::TActor& blueprint = actor.GetBlueprint();
  if (blueprint.m_pRootNode == nullptr)
  {
    return TResult::Error("rootNode can't be null");
  }

  TNode* rootNode = nullptr;
  CGE_TRY(ProcessNode(*blueprint.m_pRootNode, actor, rootNode));
  return TResult::Okay();
}

TResult CAssetManager::ProcessNode(blueprint::TNode& blueprintNode, CActor& actor, TNode*& pNode)
{
  pNode = actor.CreateNode();
  pNode->m_name      = blueprintNode.m_name;
  pNode->m_transform = blueprintNode.m_localTransform;

  CGE_TRY(CreateNodeMeshes(blueprintNode.m_meshes, pNode, actor));
  
  for (auto& child : blueprintNode.m_childs)
  {
    TNode* pChildNode = nullptr;
    CGE_TRY(ProcessNode(*child, actor, pChildNode));
    pNode->m_childs.push_back(pChildNode);
  }

  return TResult::Okay();
}

TResult CAssetManager::CreateNodeMeshes(const std::vector<blueprint::TMesh*>& meshes, TNode* pNode, CActor& actor)
{
  for (auto& mesh : meshes)
  {
    switch (mesh->m_type)
    {
      case blueprint::EMeshType::Static:
      {
        CStaticMesh* pStaticMesh = nullptr;
        CGE_TRY(CreateStaticMesh(*mesh, pStaticMesh));
        actor.AttachStaticMeshToNode(pNode, pStaticMesh);
        break;
      }
      case blueprint::EMeshType::Skinned:
      {
        CSkinnedMesh* pSkinnedMesh = nullptr;
        CGE_TRY(CreateSkinnedMesh(*mesh, pSkinnedMesh));
        actor.AttachSkinnedMeshToNode(pNode, pSkinnedMesh);
        break;
      }
    }
  }

  return TResult::Okay();
}

void CAssetManager::DestroyActor(CActor* pActor)
{
  auto removeCondition = [pActor](const std::unique_ptr<CActor>& a)
  {
    return a.get() == pActor;
  };

  auto removeIter = std::remove_if
  (
    m_assetStore.m_actors.begin(),
    m_assetStore.m_actors.end(),
    removeCondition
  );

  m_assetStore.m_actors.erase
  (
    removeIter,
    m_assetStore.m_actors.end()
  );
}

TResult CAssetManager::CreateStaticMesh(TStaticMeshCreateInfo& createInfo, CStaticMesh*& pStaticMesh)
{
  TDataHandle vertexData
  {
    .m_size  = createInfo.m_vertices.size() * sizeof(TVertexStaticMesh),
    .m_pData = createInfo.m_vertices.data(),
  };

  TDataHandle indexData
  {
    .m_size  = createInfo.m_indices.size() * sizeof(uint32_t),
    .m_pData = createInfo.m_indices.data(),
  };

  render::TDrawItemCreateInfo drawItem
  {
    .m_GeometryPassVertexShaderName = CStaticMesh::GetGeometryPassVertexShaderName(),
    .m_GeometryPassPixelShaderName  = CStaticMesh::GetGeometryPassPixelShaderName(),
    .m_ShadowPassVertexShaderName   = CStaticMesh::GetShadowPassVertexShaderName(),
    .m_ShadowPassPixelShaderName    = CStaticMesh::GetShadowPassPixelShaderName(),
    .m_vertexAttributes             = CStaticMesh::GetVertexAttributes(),
    .m_vertexData                   = vertexData,
    .m_indexData                    = indexData,
    .m_indexCount                   = createInfo.m_indices.size(),
    .m_stride                       = sizeof(TVertexStaticMesh),
    .m_textures                     = createInfo.m_textures,
  };

  auto staticMesh = std::make_unique<CStaticMesh>();
  CGE_TRY(staticMesh->Initialize(m_instance.GetRenderProxy().GetRenderer(), drawItem));

  staticMesh->SetMaterial(createInfo.m_material);

  pStaticMesh = staticMesh.get();
  m_assetStore.m_staticMeshes.push_back(std::move(staticMesh));

  return TResult::Okay();
}

TResult CAssetManager::CreateStaticMesh(blueprint::TMesh& blueprint, CStaticMesh*& pStaticMesh)
{
  TStaticMeshCreateInfo createInfo = StaticMeshCreateInfoFromMeshModel(blueprint);
  CGE_TRY(CreateStaticMesh(createInfo, pStaticMesh));
  return TResult::Okay();
}

void CAssetManager::DestroyStaticMesh(CStaticMesh* pStaticMesh)
{
  auto removeCondition = [pStaticMesh](const std::unique_ptr<CStaticMesh>& a)
  {
    return a.get() == pStaticMesh;
  };

  auto removeIter = std::remove_if
  (
    m_assetStore.m_staticMeshes.begin(),
    m_assetStore.m_staticMeshes.end(),
    removeCondition
  );

  m_assetStore.m_staticMeshes.erase
  (
    removeIter,
    m_assetStore.m_staticMeshes.end()
  );
}

TResult CAssetManager::CreateSkinnedMesh(TSkinnedMeshCreateInfo& createInfo, CSkinnedMesh*& pSkinnedMesh)
{
  TDataHandle vertexData
  {
    .m_size  = createInfo.m_vertices.size() * sizeof(TVertexSkinnedMesh),
    .m_pData = createInfo.m_vertices.data(),
  };

  TDataHandle indexData
  {
    .m_size  = createInfo.m_indices.size() * sizeof(uint32_t),
    .m_pData = createInfo.m_indices.data(),
  };

  render::TDrawItemCreateInfo drawItem
  {
    .m_GeometryPassVertexShaderName = CSkinnedMesh::GetGeometryPassVertexShaderName(),
    .m_GeometryPassPixelShaderName  = CSkinnedMesh::GetGeometryPassPixelShaderName(),
    .m_ShadowPassVertexShaderName   = CSkinnedMesh::GetShadowPassVertexShaderName(),
    .m_ShadowPassPixelShaderName    = CSkinnedMesh::GetShadowPassPixelShaderName(),
    .m_vertexAttributes             = CSkinnedMesh::GetVertexAttributes(),
    .m_vertexData                   = vertexData,
    .m_indexData                    = indexData,
    .m_indexCount                   = createInfo.m_indices.size(),
    .m_stride                       = sizeof(TVertexSkinnedMesh),
    .m_textures                     = createInfo.m_textures,
  };

  auto skinnedMesh = std::make_unique<CSkinnedMesh>();
  CGE_TRY(skinnedMesh->Initialize(m_instance.GetRenderProxy().GetRenderer(), drawItem));

  skinnedMesh->SetBlueprint(createInfo.m_pBlueprint);
  skinnedMesh->SetMaterial(createInfo.m_material);
  skinnedMesh->SetDefaultPose();

  pSkinnedMesh = skinnedMesh.get();
  m_assetStore.m_skinnedMeshes.push_back(std::move(skinnedMesh));

  return TResult::Okay();
}

TResult CAssetManager::CreateSkinnedMesh(blueprint::TMesh& blueprint, CSkinnedMesh*& pSkinnedMesh)
{
  TSkinnedMeshCreateInfo createInfo = SkinnedMeshCreateInfoFromMeshModel(blueprint);
  CGE_TRY(CreateSkinnedMesh(createInfo, pSkinnedMesh));
  return TResult::Okay();
}

void CAssetManager::DestroySkinnedMesh(CSkinnedMesh* pSkinnedMesh)
{
  auto removeCondition = [pSkinnedMesh](const std::unique_ptr<CSkinnedMesh>& a)
  {
    return a.get() == pSkinnedMesh;
  };

  auto removeIter = std::remove_if
  (
    m_assetStore.m_skinnedMeshes.begin(),
    m_assetStore.m_skinnedMeshes.end(),
    removeCondition
  );

  m_assetStore.m_skinnedMeshes.erase
  (
    removeIter,
    m_assetStore.m_skinnedMeshes.end()
  );
}

TStaticMeshCreateInfo CAssetManager::StaticMeshCreateInfoFromMeshModel(blueprint::TMesh& blueprint) const
{
  TStaticMeshCreateInfo createInfo
  {
    .m_indices  = blueprint.m_indices,
    .m_material = blueprint.m_material,
    .m_textures = blueprint.m_textures,
  };

  for (auto& vertexModel : blueprint.m_vertices)
  {
    TVertexStaticMesh vertex
    {
      .m_position = vertexModel.m_position,
      .m_normal   = vertexModel.m_normal,
      .m_texcoord = vertexModel.m_texcoord,
    };

    createInfo.m_vertices.push_back(vertex);
  }

  return createInfo;
}

TSkinnedMeshCreateInfo CAssetManager::SkinnedMeshCreateInfoFromMeshModel(blueprint::TMesh& blueprint) const
{
  TSkinnedMeshCreateInfo createInfo
  {
    .m_indices    = blueprint.m_indices,
    .m_pBlueprint = &blueprint,
    .m_material   = blueprint.m_material,
    .m_textures   = blueprint.m_textures,
  };

  for (auto& vertexModel : blueprint.m_vertices)
  {
    TVertexSkinnedMesh vertex
    {
      .m_position    = vertexModel.m_position,
      .m_normal      = vertexModel.m_normal,
      .m_texcoord    = vertexModel.m_texcoord,
      .m_boneIndices = vertexModel.m_boneIndices,
      .m_boneWeights = vertexModel.m_boneWeights,
    };

    createInfo.m_vertices.push_back(vertex);
  }

  return createInfo;
}
}
