//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/FileSystem/Assimp.h"

namespace cge::filesystem
{
TResult CAssimp::LoadActorFromFile(const std::filesystem::path& filename, blueprint::TActor& model)
{
  Assimp::Importer importer;

  importer.SetPropertyInteger(AI_CONFIG_PP_LBW_MAX_WEIGHTS, 4);

  const aiScene* pScene = importer.ReadFile(filename.string(), GetImportFlags());
  if (pScene == nullptr)
  {
    return TResult::Error("assimp: scene is nullptr");
  }

  if (pScene->HasAnimations())
  {
    model.m_pAnimationContext = std::make_shared<blueprint::TAnimationContext>();
    model.m_pAnimationContext->m_globalInverseTransform = glm::inverse(ToGlm(pScene->mRootNode->mTransformation));
  }

  for (size_t i = 0; i < pScene->mNumMeshes; i++)
  {
    aiMesh* pMesh = pScene->mMeshes[i];

    blueprint::TMesh meshModel;
    CGE_TRY(ExtractMeshModel(filename.parent_path(), pScene, pMesh, model, meshModel));

    model.m_meshes.push_back(meshModel);
  }

  if (pScene->HasAnimations())
  {
    ProcessNode(pScene, pScene->mRootNode, model.m_pAnimationContext->m_pRootBone, ToGlm(pScene->mRootNode->mTransformation), model);
    ExtractAnimations(pScene, model);
  }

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

void CAssimp::ExtractAnimations(const aiScene* pScene, blueprint::TActor& model) const
{
  auto& ctx = model.m_pAnimationContext;

  ctx->m_globalInverseTransform = glm::inverse(ToGlm(pScene->mRootNode->mTransformation));

  for (size_t a = 0; a < pScene->mNumAnimations; a++)
  {
    const aiAnimation* aiAnimation = pScene->mAnimations[a];

    ctx->m_animations.push_back(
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

      ctx->m_animations.back().m_channels.push_back(channel);
    }
  }
}

void CAssimp::ProcessNode(const aiScene* pScene, const aiNode* node, blueprint::TBone*& pBoneNode, const glm::mat4& parentTransform, blueprint::TActor& model) const
{
  const glm::mat4 localTransform = ToGlm(node->mTransformation);
  const glm::mat4 globalTransform = parentTransform * localTransform;

  std::string nodeName = node->mName.C_Str();
  if (model.m_pAnimationContext->m_boneMap.find(nodeName) == model.m_pAnimationContext->m_boneMap.end())
  {
    for (unsigned int i = 0; i < node->mNumChildren; ++i)
    {
      ProcessNode(pScene, node->mChildren[i], pBoneNode, globalTransform, model);
    }
    return;
  }

  blueprint::TBone& boneModel = model.m_pAnimationContext->m_boneMap[nodeName];
  boneModel.m_parentTransform = parentTransform;
  boneModel.m_localTransform  = localTransform;

  pBoneNode = &boneModel;

  for (unsigned int i = 0; i < node->mNumChildren; ++i)
  {
    std::string childName = node->mChildren[i]->mName.C_Str();
    if (model.m_pAnimationContext->m_boneMap.find(childName) == model.m_pAnimationContext->m_boneMap.end())
    {
      ProcessNode(pScene, node->mChildren[i], pBoneNode, globalTransform, model);
      continue;
    }
    boneModel.m_children.push_back(&model.m_pAnimationContext->m_boneMap[childName]);
    ProcessNode(pScene, node->mChildren[i], boneModel.m_children.back(), globalTransform, model);
  }
}

TResult CAssimp::ExtractMeshModel(const std::filesystem::path& modelPath, const aiScene* pScene, aiMesh* pMesh, blueprint::TActor& actorModel, blueprint::TMesh& model) const
{
  ExtractGeometry(pMesh, model);
  ExtractWeights(pMesh, model);
  ExtractMaterial(pScene, pMesh, model);
  CGE_TRY(ExtractTextures(modelPath, pScene, pMesh, model));
  ExtractBones(pMesh, actorModel, model);

  if (pMesh->HasBones())
  {
    model.m_meshType = blueprint::EMeshType::Skinned;
  }

  return TResult::Okay();
}

void CAssimp::ExtractGeometry(aiMesh* pMesh, blueprint::TMesh& model) const
{
  model.m_vertices.reserve(pMesh->mNumVertices);

  for (size_t i = 0; i < pMesh->mNumVertices; i++)
  {
    blueprint::TVertex vertex = ExtractVertex(pMesh, i);
    model.m_vertices.push_back(vertex);
  }

  for (size_t i = 0; i < pMesh->mNumFaces; i++)
  {
    const aiFace& face = pMesh->mFaces[i];
    for (size_t j = 0; j < face.mNumIndices; j++)
    {
      model.m_indices.push_back(face.mIndices[j]);
    }
  }
}

void CAssimp::ExtractBones(aiMesh* pMesh, blueprint::TActor& actorModel, blueprint::TMesh& model) const
{
  for (size_t i = 0U; i < pMesh->mNumBones; i++)
  {
    const aiBone* pBone = pMesh->mBones[i];
    const aiMatrix4x4 offsetMatrix = pBone->mOffsetMatrix;

    blueprint::TBone boneModel
    {
      .m_boneIndex    = i,
      .m_offsetMatrix = ToGlm(offsetMatrix),
    };

    std::string nodeName = pBone->mName.C_Str();
    actorModel.m_pAnimationContext->m_boneMap[nodeName] = boneModel;
  }
}

void CAssimp::ExtractMaterial(const aiScene* pScene, aiMesh* pMesh, blueprint::TMesh& model) const
{
  if (pMesh->mMaterialIndex >= pScene->mNumMaterials)
    return;

  const aiMaterial* pMaterial = pScene->mMaterials[pMesh->mMaterialIndex];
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