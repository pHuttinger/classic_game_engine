//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../Inc/ResourceManager.h"

namespace cge::render
{
CResourceManager::CResourceManager(CBackend& backend)
  : m_backend(backend)
{
}

TResult CResourceManager::GetSampler(const rhi::TSamplerCreateInfo& createInfo, std::shared_ptr<rhi::ISampler>& pSampler)
{
  std::string key = GetSamplerKey(createInfo);
  if (m_samplers.find(key) == m_samplers.end())
  {
    std::unique_ptr<rhi::ISampler> sampler;
    if (TResult result = m_backend.GetInstance().CreateSampler(createInfo, sampler); result.IsError())
    {
      return result;
    }

    m_samplers[key] = std::move(sampler);
  }

  pSampler = m_samplers[key];
  return TResult::Okay();
}

TResult CResourceManager::GetVertexDescriptor(const std::vector<TVertexAttribute>& vertexAttributes, const std::string& vertexShaderName, std::shared_ptr<rhi::IVertexDescriptor>& pVertexDescriptor)
{
  std::shared_ptr<rhi::IVertexShader> pVertexShader;
  if (TResult result = GetVertexShader(vertexShaderName, pVertexShader); result.IsError())
  {
    return result;
  }

  std::string key = GetVertexDescriptorKey(vertexAttributes);
  if (m_vertexDescriptors.find(key) == m_vertexDescriptors.end())
  {
    rhi::TVertexDescriptorCreateInfo createInfo
    {
      .m_pVertexShader        = pVertexShader.get(),
      .m_vertexAttributeInfos = vertexAttributes,
    };

    std::unique_ptr<rhi::IVertexDescriptor> pVertexDescriptor;
    if (TResult result = m_backend.GetInstance().CreateVertexDescriptor(createInfo, pVertexDescriptor); result.IsError())
    {
      return result;
    }

    m_vertexDescriptors[key] = std::move(pVertexDescriptor);
  }

  pVertexDescriptor = m_vertexDescriptors[key];
  return TResult::Okay();
}

TResult CResourceManager::GetVertexShader(const std::string& shaderName, std::shared_ptr<rhi::IVertexShader>& pVertexShader)
{
  if (m_vertexShaders.find(shaderName) == m_vertexShaders.end())
  {
    rhi::TVertexShaderCreateInfo createInfo
    {
      .m_shaderName = shaderName
    };

    std::unique_ptr<rhi::IVertexShader> pVertexShader;
    if (TResult result = m_backend.GetInstance().CreateVertexShader(createInfo, pVertexShader); result.IsError())
    {
      return result;
    }

    m_vertexShaders[shaderName] = std::move(pVertexShader);
  }

  pVertexShader = m_vertexShaders[shaderName];
  return TResult::Okay();
}

TResult CResourceManager::GetPixelShader(const std::string& shaderName, std::shared_ptr<rhi::IPixelShader>& pPixelShader)
{
  if (m_pixelShaders.find(shaderName) == m_pixelShaders.end())
  {
    rhi::TPixelShaderCreateInfo createInfo
    {
      .m_shaderName = shaderName
    };

    std::unique_ptr<rhi::IPixelShader> pVertexShader;
    if (TResult result = m_backend.GetInstance().CreatePixelShader(createInfo, pVertexShader); result.IsError())
    {
      return result;
    }

    m_pixelShaders[shaderName] = std::move(pVertexShader);
  }

  pPixelShader = m_pixelShaders[shaderName];
  return TResult::Okay();
}

TResult CResourceManager::GetTexture(const rhi::TTextureCreateInfo createInfo, std::shared_ptr<rhi::ITexture>& pTexture)
{
  std::string key = GetTextureKey(createInfo);
  if (m_textures.find(key) == m_textures.end())
  {
    std::unique_ptr<rhi::ITexture> pTexture;
    if (TResult result = m_backend.GetInstance().CreateTexture(createInfo, pTexture); result.IsError())
    {
      return result;
    }

    createInfo.m_imageData.Release();
    m_textures[key] = std::move(pTexture);
  }

  pTexture = m_textures[key];
  return TResult::Okay();
}

TResult CResourceManager::GetRasterizerState(const ERasterizerState rasterizerState, std::shared_ptr<rhi::IRasterizerState>& pRasterizerState)
{
  if (m_rasterizerStates.find(rasterizerState) == m_rasterizerStates.end())
  {
    rhi::TRasterizerStateCreateInfo createInfo = GetRasterizerStateCreateInfo(rasterizerState);
    std::unique_ptr<rhi::IRasterizerState> pRasterizerState;
    if (TResult result = m_backend.GetInstance().CreateRasterizerState(createInfo, pRasterizerState); result.IsError())
    {
      return result;
    }
    m_rasterizerStates[rasterizerState] = std::move(pRasterizerState);
  }

  pRasterizerState = m_rasterizerStates[rasterizerState];
  return TResult::Okay();
}

TResult CResourceManager::GetConstantBuffer(const TShaderDataCreateInfo& createInfo, std::shared_ptr<rhi::IBuffer>& pBuffer)
{
  std::string key = GetShaderDataCreateInfoKey(createInfo);
  if(m_constantBuffers.find(key) == m_constantBuffers.end())
  {
    rhi::TBufferCreateInfo bufferCreateInfo
    {
      .m_usage      = rhi::EBufferUsage::Default,
      .m_bufferType = rhi::EBufferType::ConstantBuffer,
      .m_size       = createInfo.m_size,
    };

    std::unique_ptr<rhi::IBuffer> pBuffer;
    if (TResult result = m_backend.GetInstance().CreateBuffer(bufferCreateInfo, pBuffer); result.IsError())
    {
      return result;
    }

    m_constantBuffers[key] = std::move(pBuffer);
  }

  pBuffer = m_constantBuffers[key];
  return TResult::Okay();
}

rhi::TRasterizerStateCreateInfo CResourceManager::GetRasterizerStateCreateInfo(const ERasterizerState rasterizerState) const
{
  if (ERasterizerState::SolidNoCull == rasterizerState)
  {
    return
    {
      .m_fillMode  = rhi::EFillMode::Solid,
      .m_cullMode  = rhi::ECullMode::None,
      .m_frontFace = rhi::EFrontFace::Clockwise
    };
  }
  else if (ERasterizerState::Wireframe == rasterizerState)
  {
    return
    {
      .m_fillMode  = rhi::EFillMode::Wireframe,
      .m_cullMode  = rhi::ECullMode::None,
      .m_frontFace = rhi::EFrontFace::Clockwise
    };
  }

  return
  {
    .m_fillMode  = rhi::EFillMode::Solid,
    .m_cullMode  = rhi::ECullMode::Back,
    .m_frontFace = rhi::EFrontFace::Clockwise
  };
}

std::string CResourceManager::GetShaderDataCreateInfoKey(const TShaderDataCreateInfo& createInfo) const
{
  std::string hashStr = std::to_string(createInfo.m_hash);
  std::string destStr = std::to_string(static_cast<uint32_t>(createInfo.m_destination));
  std::string sizeStr = std::to_string(createInfo.m_size);
  return hashStr + ":" + destStr + ":" + sizeStr;
}

std::string CResourceManager::GetSamplerKey(const rhi::TSamplerCreateInfo& createInfo) const
{
  std::string filterStr = std::to_string(static_cast<uint32_t>(createInfo.m_filter));
  std::string comparStr = std::to_string(static_cast<uint32_t>(createInfo.m_comparison));
  return filterStr + ":" + comparStr;
}

std::string CResourceManager::GetTextureKey(const rhi::TTextureCreateInfo createInfo) const
{
  return createInfo.m_textureName;
}

std::string CResourceManager::GetVertexDescriptorKey(const std::vector<TVertexAttribute>& vertexAttributes) const
{
  std::string key;
  for (auto& attribute : vertexAttributes)
  {
    key +=
      std::string(":") +
      std::to_string(static_cast<int>(attribute.m_format)) + "|" +
      std::to_string(static_cast<int>(attribute.m_usage));
  }
  return key;
}
}