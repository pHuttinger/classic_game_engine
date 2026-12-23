//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Blueprint.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#pragma comment(lib, "assimp-vc143-mt.lib")

namespace cge::filesystem
{
//----------------------------------------------------
// CAssimp
//----------------------------------------------------
class CAssimp final
{
public:

  TResult LoadActorFromFile(const std::filesystem::path& filename, blueprint::TActor& model);

private:

  uint32_t GetImportFlags() const;
  void ExtractAnimations(const aiScene* pScene, blueprint::TActor& model) const;
  void ProcessNode(const aiScene* pScene, const aiNode* node, blueprint::TBone*& pBoneNode, const glm::mat4& parentTransform, blueprint::TActor& model) const;
  TResult ExtractMeshModel(const std::filesystem::path& modelPath, const aiScene* pScene, aiMesh* pMesh, blueprint::TActor& actorModel, blueprint::TMesh& model) const;
  void ExtractGeometry(aiMesh* pMesh, blueprint::TMesh& model) const;
  void ExtractBones(aiMesh* pMesh, blueprint::TActor& actorModel, blueprint::TMesh& model) const;
  void ExtractMaterial(const aiScene* pScene, aiMesh* pMesh, blueprint::TMesh& model) const;
  TResult ExtractTextures(const std::filesystem::path& modelPath, const aiScene* pScene, aiMesh* pMesh, blueprint::TMesh& model) const;
  blueprint::TVertex ExtractVertex(aiMesh* pMesh, const size_t vertexIndex) const;
  void ExtractWeights(aiMesh* pMesh, blueprint::TMesh& model) const;

  glm::mat4 ToGlm(const aiMatrix4x4& m) const;
  glm::quat ToGlm(const aiQuaternion& q) const;
  glm::vec3 ToGlm(const aiVector3D& v) const;
};
}
