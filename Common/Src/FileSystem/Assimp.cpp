//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/FileSystem/Assimp.h"

namespace cge::filesystem
{
TResult CAssimp::LoadActorFromFile(const std::filesystem::path& filename, std::unique_ptr<blueprint::TActor>& pActorBlueprint)
{
  Assimp::Importer importer;

  importer.SetPropertyInteger(AI_CONFIG_PP_LBW_MAX_WEIGHTS, 4);

  const aiScene* pScene = importer.ReadFile(filename.string(), GetImportFlags());
  if (pScene == nullptr)
  {
    return TResult::Error("assimp: scene is nullptr");
  }

  pActorBlueprint = std::make_unique<blueprint::TActor>();

  blueprint::TActor& actor = *pActorBlueprint;

  ExtractMeshes(filename, pScene, actor);
  ProcessNode(pScene->mRootNode, actor.m_pRootNode, ToGlm(pScene->mRootNode->mTransformation), actor);
  ExtractAnimations(pScene, actor);

  return TResult::Okay();
}

uint32_t CAssimp::GetImportFlags() const
{
  return aiProcess_Triangulate      |
         aiProcess_GenNormals       |
         aiProcess_CalcTangentSpace |
         aiProcess_FlipUVs          |
         aiProcess_LimitBoneWeights |
         aiProcess_GlobalScale      ;
}

TResult CAssimp::ExtractMeshes(const std::filesystem::path& filename, const aiScene* pScene, blueprint::TActor& actor) const
{
  for (size_t i = 0; i < pScene->mNumMeshes; i++)
  {
    aiMesh* pAiMesh = pScene->mMeshes[i];

    blueprint::TMesh mesh;
    CGE_TRY(ExtractMesh(filename.parent_path(), pScene, pAiMesh, actor, mesh));

    actor.m_meshes.push_back(mesh);
  }

  return TResult::Okay();
}

TResult CAssimp::ExtractMesh(const std::filesystem::path& filepath, const aiScene* pAiScene, aiMesh* pAiMesh, blueprint::TActor& actor, blueprint::TMesh& mesh) const
{
  mesh.m_name = pAiMesh->mName.C_Str();

  ExtractGeometry(pAiMesh, mesh);
  ExtractWeights(pAiMesh, mesh);
  ExtractMaterial(pAiScene, pAiMesh, mesh);
  ExtractBones(pAiMesh, actor, mesh);
  CGE_TRY(ExtractTextures(filepath, pAiScene, pAiMesh, mesh));

  if (pAiMesh->HasBones())
  {
    mesh.m_type = blueprint::EMeshType::Skinned;
  }

  return TResult::Okay();
}

void CAssimp::ExtractAnimations(const aiScene* pScene, blueprint::TActor& actor) const
{
  for (size_t a = 0; a < pScene->mNumAnimations; a++)
  {
    const aiAnimation* aiAnimation = pScene->mAnimations[a];

    actor.m_animations.push_back(
    {
      .m_name           = aiAnimation->mName.C_Str(),
      .m_duration       = aiAnimation->mDuration,
      .m_ticksPerSecond = aiAnimation->mTicksPerSecond,
    });

    for (size_t c = 0; c < aiAnimation->mNumChannels; c++)
    {
      const aiNodeAnim* nodeAnim = aiAnimation->mChannels[c];

      blueprint::TChannel channel
      {
        .m_nodeName = nodeAnim->mNodeName.C_Str(),
      };

      for (size_t p = 0; p < nodeAnim->mNumPositionKeys; p++)
      {
        const aiVectorKey& positionKey = nodeAnim->mPositionKeys[p];
        const blueprint::TVec3Key posKey{ .m_time = positionKey.mTime, .m_value = ToGlm(positionKey.mValue) };
        channel.m_positionKeys.push_back(posKey);
      }

      for (size_t r = 0; r < nodeAnim->mNumRotationKeys; r++)
      {
        const aiQuatKey& rotationKey = nodeAnim->mRotationKeys[r];
        const blueprint::TQuatKey rotKey{ .m_time = rotationKey.mTime, .m_value = ToGlm(rotationKey.mValue) };
        channel.m_rotationKeys.push_back(rotKey);
      }

      for (size_t s = 0; s < nodeAnim->mNumScalingKeys; s++)
      {
        const aiVectorKey& scaleKey = nodeAnim->mScalingKeys[s];
        const blueprint::TVec3Key scalKey{ .m_time = scaleKey.mTime, .m_value = ToGlm(scaleKey.mValue) };
        channel.m_scalingKeys.push_back(scalKey);
      }

      actor.m_animations.back().m_channels.push_back(channel);
    }
  }
}

void CAssimp::ProcessNode(const aiNode* pAiNode, blueprint::TNode*& pNode, const glm::mat4& parentTransform, blueprint::TActor& actor) const
{
  const glm::mat4 localTransform = ToGlm(pAiNode->mTransformation);
  const std::string name = pAiNode->mName.C_Str();

  actor.m_nodeStore.emplace_back(std::make_unique<blueprint::TNode>());
  pNode = actor.m_nodeStore.back().get();
  pNode->m_name            = name;
  pNode->m_parentTransform = parentTransform;
  pNode->m_localTransform  = localTransform;

  if (actor.m_boneMap.find(name) != actor.m_boneMap.end())
  {
    blueprint::TBone& bone = actor.m_boneMap[name];
    bone.m_localTransform  = localTransform;
    bone.m_parentTransform = parentTransform;
    pNode->m_pBone         = &bone;
  }

  for (size_t i = 0U; i < pAiNode->mNumMeshes; i++)
  {
    blueprint::TMesh& mesh = actor.m_meshes[pAiNode->mMeshes[i]];
    pNode->m_meshes.push_back(&mesh);
  }

  for (size_t i = 0U; i < pAiNode->mNumChildren; i++)
  {
    const glm::mat4 globalTransform = parentTransform * localTransform;

    pNode->m_childs.emplace_back();
    ProcessNode(pAiNode->mChildren[i], pNode->m_childs.back(), globalTransform, actor);
  }
}

void CAssimp::ExtractGeometry(aiMesh* pAiMesh, blueprint::TMesh& model) const
{
  model.m_vertices.reserve(pAiMesh->mNumVertices);

  for (size_t i = 0; i < pAiMesh->mNumVertices; i++)
  {
    blueprint::TVertex vertex = ExtractVertex(pAiMesh, i);
    model.m_vertices.push_back(vertex);
  }

  for (size_t i = 0; i < pAiMesh->mNumFaces; i++)
  {
    const aiFace& face = pAiMesh->mFaces[i];
    for (size_t j = 0; j < face.mNumIndices; j++)
    {
      model.m_indices.push_back(face.mIndices[j]);
    }
  }
}

void CAssimp::ExtractBones(aiMesh* pAiMesh, blueprint::TActor& actor, blueprint::TMesh& mesh) const
{
  for (size_t i = 0U; i < pAiMesh->mNumBones; i++)
  {
    const aiBone* pBone = pAiMesh->mBones[i];

    blueprint::TBone bone
    {
      .m_boneIndex    = i,
      .m_offsetMatrix = ToGlm(pBone->mOffsetMatrix),
    };

    std::string name = pBone->mName.C_Str();
    if (actor.m_boneMap.find(name) == actor.m_boneMap.end())
    {
      actor.m_boneMap[name] = bone;
      mesh.m_bones.push_back(&actor.m_boneMap[name]);
    }
  }
}

void CAssimp::ExtractMaterial(const aiScene* pAiScene, aiMesh* pAiMesh, blueprint::TMesh& model) const
{
  if (pAiMesh->mMaterialIndex >= pAiScene->mNumMaterials)
  {
    return;
  }

  const aiMaterial* pMaterial = pAiScene->mMaterials[pAiMesh->mMaterialIndex];
  blueprint::TMaterial& material = model.m_material;

  aiColor4D baseColor;
  if (pMaterial->Get(AI_MATKEY_BASE_COLOR, baseColor) != AI_SUCCESS)
  {
    pMaterial->Get(AI_MATKEY_COLOR_DIFFUSE, baseColor);
  }

  const glm::vec3 srgb = glm::pow(glm::vec3(baseColor.r, baseColor.g, baseColor.b), glm::vec3(1.0f / 2.2f));
  material.m_baseColor = glm::vec4(srgb, baseColor.a); // Alpha bleibt linear

  pMaterial->Get(AI_MATKEY_ROUGHNESS_FACTOR, material.m_roughness);
  pMaterial->Get(AI_MATKEY_METALLIC_FACTOR, material.m_metallic);

  aiColor3D emissive(0.0f, 0.0f, 0.0f);
  pMaterial->Get(AI_MATKEY_COLOR_EMISSIVE, emissive);

  float intensity = 1.0f;
  pMaterial->Get(AI_MATKEY_EMISSIVE_INTENSITY, intensity);

  material.m_emissive = std::max({ emissive.r, emissive.g, emissive.b }) * intensity;
}

TResult CAssimp::ExtractTextures(const std::filesystem::path& modelPath, const aiScene* pScene, aiMesh* pMesh, blueprint::TMesh& model) const
{
  if (!pMesh || pMesh->mMaterialIndex >= pScene->mNumMaterials)
  {
    return TResult::Okay();
  }

  const aiMaterial* pMaterial = pScene->mMaterials[pMesh->mMaterialIndex];

  aiString path;
  if (pMaterial->GetTexture(aiTextureType_BASE_COLOR, 0, &path) != AI_SUCCESS)
  {
    return TResult::Okay();
  }

  filesystem::CImageLoader imageLoader;
  filesystem::TImageData imageData;
  std::string textureName;
  if (const aiTexture* aiTex = pScene->GetEmbeddedTexture(path.C_Str()))
  {
    TMemoryImageInfo info
    {
      .m_pData = aiTex->pcData,
      .m_width = aiTex->mWidth,
    };

    textureName = modelPath.string() + ":" + path.C_Str();
    CGE_TRY(imageLoader.Load(info, imageData));
  }
  else
  {
    std::filesystem::path texturePath = modelPath / path.C_Str();
    textureName = texturePath.string();
    CGE_TRY(imageLoader.Load(texturePath.string(), imageData));
  }

  blueprint::TTexture texture
  {
    .m_textureName = textureName,
    .m_data        = imageData,
  };

  model.m_material.m_baseColor.a = 0.0f;
  model.m_textures.push_back(texture);

  return TResult::Okay();
}

blueprint::TVertex CAssimp::ExtractVertex(aiMesh* pMesh, const size_t vertexIndex) const
{
  blueprint::TVertex vertex;
  vertex.m_position.x = pMesh->mVertices[vertexIndex].x;
  vertex.m_position.y = pMesh->mVertices[vertexIndex].y;
  vertex.m_position.z = pMesh->mVertices[vertexIndex].z;

  if (pMesh->HasNormals())
  {
    vertex.m_normal.x = pMesh->mNormals[vertexIndex].x;
    vertex.m_normal.y = pMesh->mNormals[vertexIndex].y;
    vertex.m_normal.z = pMesh->mNormals[vertexIndex].z;
  }

  if (pMesh->HasTextureCoords(0U))
  {
    vertex.m_texcoord.x = pMesh->mTextureCoords[0U][vertexIndex].x;
    vertex.m_texcoord.y = pMesh->mTextureCoords[0U][vertexIndex].y;
  }

  return vertex;
}

void CAssimp::ExtractWeights(aiMesh* pMesh, blueprint::TMesh& model) const
{
  std::unordered_map<size_t, std::vector<blueprint::TWeight>> weightsPerVertex;
  for (size_t i = 0; i < pMesh->mNumBones; i++)
  {
    const aiBone* bone = pMesh->mBones[i];
    for (size_t j = 0; j < bone->mNumWeights; j++)
    {
      const size_t vertexIndex = bone->mWeights[j].mVertexId;
      const blueprint::TWeight weight {i, bone->mWeights[j].mWeight};
      weightsPerVertex[vertexIndex].push_back(weight);
    }
  }

  for (auto& keyVal : weightsPerVertex)
  {
    blueprint::TVertex& vertex = model.m_vertices[keyVal.first];
    std::vector<blueprint::TWeight> weights = keyVal.second;
    for (size_t i = 0U; i < weights.size(); i++)
    {
      switch (i)
      {
        case 0U: vertex.m_boneWeights.x = weights[i].m_weight; vertex.m_boneIndices.x = weights[i].m_boneIndex; break;
        case 1U: vertex.m_boneWeights.y = weights[i].m_weight; vertex.m_boneIndices.y = weights[i].m_boneIndex; break;
        case 2U: vertex.m_boneWeights.z = weights[i].m_weight; vertex.m_boneIndices.z = weights[i].m_boneIndex; break;
        case 3U: vertex.m_boneWeights.w = weights[i].m_weight; vertex.m_boneIndices.w = weights[i].m_boneIndex; break;
      }
    }
  }
}

glm::mat4 CAssimp::ToGlm(const aiMatrix4x4& m) const
{
  return
  {
    m.a1, m.b1, m.c1, m.d1,
    m.a2, m.b2, m.c2, m.d2,
    m.a3, m.b3, m.c3, m.d3,
    m.a4, m.b4, m.c4, m.d4
  };
}

glm::quat CAssimp::ToGlm(const aiQuaternion& q) const
{
  return glm::quat(q.w, q.x, q.y, q.z);
}

glm::vec3 CAssimp::ToGlm(const aiVector3D& v) const
{
  return glm::vec3(v.x, v.y, v.z);
}
}