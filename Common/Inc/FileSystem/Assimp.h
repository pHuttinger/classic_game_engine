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

  TResult LoadActorFromFile(const std::filesystem::path& filename, std::unique_ptr<blueprint::TActor>& pActorBlueprint);

private:

  uint32_t GetImportFlags() const;
  TResult ExtractMeshes(const std::filesystem::path& filename, const aiScene* pScene, blueprint::TActor& actor) const;
  TResult ExtractMesh(const std::filesystem::path& filepath, const aiScene* pScene, aiMesh* pAiMesh, blueprint::TActor& actor, blueprint::TMesh& mesh) const;
  void ExtractAnimations(const aiScene* pAiScene, blueprint::TActor& actor) const;
  void ProcessNode(const aiNode* pAiNode, blueprint::TNode*& pNode, const glm::mat4& parentTransform, blueprint::TActor& actor) const;
  void ExtractGeometry(aiMesh* pAiMesh, blueprint::TMesh& mesh) const;
  void ExtractBones(aiMesh* pAiMesh, blueprint::TActor& actor, blueprint::TMesh& mesh) const;
  void ExtractMaterial(const aiScene* pAiScene, aiMesh* pMesh, blueprint::TMesh& mesh) const;
  TResult ExtractTextures(const std::filesystem::path& filepath, const aiScene* pScene, aiMesh* pMesh, blueprint::TMesh& mesh) const;
  blueprint::TVertex ExtractVertex(aiMesh* pAiMesh, const size_t vertexIndex) const;
  void ExtractWeights(aiMesh* pAiMesh, blueprint::TMesh& mesh) const;

  glm::mat4 ToGlm(const aiMatrix4x4& m) const;
  glm::quat ToGlm(const aiQuaternion& q) const;
  glm::vec3 ToGlm(const aiVector3D& v) const;
};
}
