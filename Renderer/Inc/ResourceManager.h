//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "Backend.h"
#include "ShaderData.h"

namespace cge::render
{
class CResourceManager final
{
public:

  CResourceManager(CBackend& backend);

  TResult GetSampler         (const rhi::TSamplerCreateInfo& createInfo, std::shared_ptr<rhi::ISampler>& pSampler);
  TResult GetVertexDescriptor(const std::vector<TVertexAttribute>& vertexAttributes, const std::string& vertexShaderName, std::shared_ptr<rhi::IVertexDescriptor>& pVertexDescriptor);
  TResult GetVertexShader    (const std::string& shaderName, std::shared_ptr<rhi::IVertexShader>& pVertexShader);
  TResult GetPixelShader     (const std::string& shaderName, std::shared_ptr<rhi::IPixelShader>& pVixelShader);
  TResult GetTexture         (const rhi::TTextureCreateInfo createInfo, std::shared_ptr<rhi::ITexture>& pTexture);
  TResult GetRasterizerState (const ERasterizerState rasterizerState, std::shared_ptr<rhi::IRasterizerState>& pRasterizerState);
  TResult GetConstantBuffer  (const TShaderDataCreateInfo& createInfo, std::shared_ptr<rhi::IBuffer>& pBuffer);

private:

  rhi::TRasterizerStateCreateInfo GetRasterizerStateCreateInfo(const ERasterizerState rasterizerState) const;
  std::string GetVertexDescriptorKey(const std::vector<TVertexAttribute>& vertexAttributes) const;
  std::string GetShaderDataCreateInfoKey(const TShaderDataCreateInfo& createInfo) const;
  std::string GetSamplerKey(const rhi::TSamplerCreateInfo& createInfo) const;
  std::string GetTextureKey(const rhi::TTextureCreateInfo createInfo) const;

  CBackend& m_backend;

  std::unordered_map<std::string, std::shared_ptr<rhi::ISampler>>              m_samplers;
  std::unordered_map<std::string, std::shared_ptr<rhi::IVertexDescriptor>>     m_vertexDescriptors;
  std::unordered_map<std::string, std::shared_ptr<rhi::IVertexShader>>         m_vertexShaders;
  std::unordered_map<std::string, std::shared_ptr<rhi::IPixelShader>>          m_pixelShaders;
  std::unordered_map<std::string, std::shared_ptr<rhi::ITexture>>              m_textures;
  std::unordered_map<std::string, std::shared_ptr<rhi::IBuffer>>               m_constantBuffers;
  std::unordered_map<ERasterizerState, std::shared_ptr<rhi::IRasterizerState>> m_rasterizerStates;
};
}