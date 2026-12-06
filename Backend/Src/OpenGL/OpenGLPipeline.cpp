#include "../../Inc/OpenGL/OpenGLPipeline.h"
#include "../../Inc/OpenGL/OpenGLBuffer.h"
#include "../../Inc/OpenGL/OpenGLDepthBuffer.h"
#include "../../Inc/OpenGL/OpenGLRenderTarget.h"
#include "../../Inc/OpenGL/OpenGLVertexShader.h"
#include "../../Inc/OpenGL/OpenGLPixelShader.h"
#include "../../Inc/OpenGL/OpenGLSampler.h"
#include "../../Inc/OpenGL/OpenGLVertexDescriptor.h"
#include "../../Inc/OpenGL/OpenGLRasterizerState.h"
#include "../../Inc/OpenGL/OpenGLTexture.h"
#include <algorithm>
#include <string>
#include <vector>

namespace cge::rhi::opengl
{
namespace
{
bool IsSamplerType(gl::GLenum type)
{
  switch (type)
  {
    case gl::SAMPLER_1D:
    case gl::SAMPLER_2D:
    case gl::SAMPLER_3D:
    case gl::SAMPLER_CUBE:
    case gl::SAMPLER_1D_SHADOW:
    case gl::SAMPLER_2D_SHADOW:
    case gl::SAMPLER_2D_ARRAY:
    case gl::INT_SAMPLER_2D:
    case gl::UNSIGNED_INT_SAMPLER_2D:
      return true;
    default:
      return false;
  }
}
}

CPipeline::CPipeline(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
  gl::GenFramebuffers(1, &m_framebuffer);
}

CPipeline::~CPipeline()
{
  if (m_program != 0)
    gl::DeleteProgram(m_program);
  if (m_framebuffer != 0)
    gl::DeleteFramebuffers(1, &m_framebuffer);
}

void CPipeline::Present()
{
  SwapBuffers(m_instance.GetDeviceContext());
}

void CPipeline::SetVertexTopology(EVertexTopology topology)
{
  m_topology = topology;
}

void CPipeline::BindRenderTargets(const std::vector<IRenderTarget*>& renderTargets, IDepthBuffer* depthBuffer)
{
  if (renderTargets.empty())
  {
    gl::BindFramebuffer(gl::FRAMEBUFFER, 0);
    return;
  }

  gl::BindFramebuffer(gl::FRAMEBUFFER, m_framebuffer);

  std::vector<gl::GLenum> drawAttachments;
  drawAttachments.reserve(renderTargets.size());

  uint16_t width = 0;
  uint16_t height = 0;
  for (size_t i = 0; i < renderTargets.size(); ++i)
  {
    auto* renderTarget = static_cast<CRenderTarget*>(renderTargets[i]);
    const gl::GLenum attachment = gl::COLOR_ATTACHMENT0 + static_cast<gl::GLenum>(i);
    gl::FramebufferTexture2D(gl::FRAMEBUFFER, attachment, gl::TEXTURE_2D,
                              renderTarget->GetTexture(), 0);
    drawAttachments.push_back(attachment);
    width = renderTarget->GetWidth();
    height = renderTarget->GetHeight();
  }

  if (depthBuffer != nullptr)
  {
    auto* depth = static_cast<CDepthBuffer*>(depthBuffer);
    gl::FramebufferTexture2D(gl::FRAMEBUFFER, gl::DEPTH_STENCIL_ATTACHMENT,
                              gl::TEXTURE_2D, depth->GetTexture(), 0);
  }
  else
  {
    gl::FramebufferTexture2D(gl::FRAMEBUFFER, gl::DEPTH_STENCIL_ATTACHMENT,
                              gl::TEXTURE_2D, 0, 0);
  }

  gl::DrawBuffers(static_cast<gl::GLsizei>(drawAttachments.size()), drawAttachments.data());
  if (gl::CheckFramebufferStatus(gl::FRAMEBUFFER) != gl::FRAMEBUFFER_COMPLETE)
  {
    CGE_ERROR("OpenGL: render-target combination produced an incomplete framebuffer.");
    gl::BindFramebuffer(gl::FRAMEBUFFER, 0);
    return;
  }

  gl::Viewport(0, 0, width, height);
}

void CPipeline::BindVertexShader(IVertexShader* shader)
{
  auto* typedShader = static_cast<CVertexShader*>(shader);
  if (m_vertexShader != typedShader)
  {
    m_vertexShader = typedShader;
    if (m_program != 0)
    {
      gl::DeleteProgram(m_program);
      m_program = 0;
    }
  }
}

void CPipeline::BindPixelShader(IPixelShader* shader)
{
  auto* typedShader = static_cast<CPixelShader*>(shader);
  if (m_pixelShader != typedShader)
  {
    m_pixelShader = typedShader;
    if (m_program != 0)
    {
      gl::DeleteProgram(m_program);
      m_program = 0;
    }
  }
}

void CPipeline::BindPixelShaderResources(const std::vector<IRenderTarget*>& renderTargets)
{
  for (size_t i = 0; i < renderTargets.size(); ++i)
  {
    auto* renderTarget = static_cast<CRenderTarget*>(renderTargets[i]);
    gl::ActiveTexture(gl::TEXTURE0 + static_cast<gl::GLenum>(i));
    gl::BindTexture(gl::TEXTURE_2D, renderTarget->GetTexture());
  }
}

void CPipeline::BindPixelShaderResources(size_t slot, IBuffer* buffer)
{
  auto* typedBuffer = static_cast<CBuffer*>(buffer);
  gl::BindBufferBase(gl::UNIFORM_BUFFER, static_cast<gl::GLuint>(16 + slot), typedBuffer->GetBuffer());
}

void CPipeline::BindVertexShaderResources(size_t slot, IBuffer* buffer)
{
  auto* typedBuffer = static_cast<CBuffer*>(buffer);
  gl::BindBufferBase(gl::UNIFORM_BUFFER, static_cast<gl::GLuint>(slot), typedBuffer->GetBuffer());
}

void CPipeline::BindSampler(ISampler* sampler)
{
  auto* typedSampler = static_cast<CSampler*>(sampler);
  gl::BindSampler(0, typedSampler->GetSampler());
}

void CPipeline::BindVertexDescriptor(IVertexDescriptor* descriptor)
{
  m_vertexDescriptor = static_cast<CVertexDescriptor*>(descriptor);
  m_vertexDescriptor->Bind();
}

void CPipeline::BindVertexBuffer(IBuffer* vertexBuffer)
{
  auto* typedBuffer = static_cast<CBuffer*>(vertexBuffer);
  if (m_vertexDescriptor != nullptr)
  {
    m_vertexDescriptor->ConfigureVertexBuffer(
      typedBuffer->GetBuffer(),
      static_cast<gl::GLsizei>(typedBuffer->GetCreateInfo().m_stride));
  }
  else
  {
    gl::BindBuffer(gl::ARRAY_BUFFER, typedBuffer->GetBuffer());
  }
}

void CPipeline::BindIndexBuffer(IBuffer* indexBuffer)
{
  auto* typedBuffer = static_cast<CBuffer*>(indexBuffer);
  m_indexBuffer = typedBuffer->GetBuffer();
  gl::BindBuffer(gl::ELEMENT_ARRAY_BUFFER, m_indexBuffer);
}

void CPipeline::UpdateBuffer(IBuffer* buffer, const TBufferUpdateInfo& updateInfo)
{
  auto* typedBuffer = static_cast<CBuffer*>(buffer);
  gl::BindBuffer(typedBuffer->GetTarget(), typedBuffer->GetBuffer());
  gl::BufferSubData(typedBuffer->GetTarget(), 0,
                    static_cast<gl::GLsizeiptr>(typedBuffer->GetCreateInfo().m_size),
                    updateInfo.m_pData);
}

void CPipeline::BindRasterizerState(IRasterizerState* rasterizerState)
{
  static_cast<CRasterizerState*>(rasterizerState)->Bind();
}

void CPipeline::BindTextures(const std::vector<ITexture*> textures)
{
  for (size_t i = 0; i < textures.size(); ++i)
  {
    auto* texture = static_cast<CTexture*>(textures[i]);
    gl::ActiveTexture(gl::TEXTURE0 + static_cast<gl::GLenum>(i));
    gl::BindTexture(gl::TEXTURE_2D, texture->GetTexture());
  }
}

TResult CPipeline::EnsureProgram()
{
  if (m_vertexShader == nullptr || m_pixelShader == nullptr)
    return TResult::Error("OpenGL: both shader stages must be bound before DrawIndexed.");

  if (m_program != 0)
  {
    gl::UseProgram(m_program);
    return TResult::Okay();
  }

  m_program = gl::CreateProgram();
  if (m_program == 0)
    return TResult::Error("OpenGL: glCreateProgram failed.");

  gl::AttachShader(m_program, m_vertexShader->GetShader());
  gl::AttachShader(m_program, m_pixelShader->GetShader());
  gl::LinkProgram(m_program);

  gl::GLint linked = 0;
  gl::GetProgramiv(m_program, gl::LINK_STATUS, &linked);
  if (linked == 0)
  {
    gl::GLint logLength = 0;
    gl::GetProgramiv(m_program, gl::INFO_LOG_LENGTH, &logLength);
    std::string log(static_cast<size_t>(logLength > 1 ? logLength : 1), '\0');
    gl::GetProgramInfoLog(m_program, logLength, nullptr, log.data());
    gl::DeleteProgram(m_program);
    m_program = 0;
    return TResult::Error("OpenGL program link failed: " + log);
  }

  gl::UseProgram(m_program);
  BindProgramResources();
  return TResult::Okay();
}

void CPipeline::BindProgramResources()
{
  // RHI exposes independent vertex/pixel constant-buffer slots. OpenGL UBO
  // bindings are shared by both stages, so vertex slots use 0..15 and pixel
  // slots use 16..31. The GLSL block order within each stage maps to the
  // corresponding RHI slot order.
  gl::GLint blockCount = 0;
  gl::GetProgramiv(m_program, gl::ACTIVE_UNIFORM_BLOCKS, &blockCount);
  gl::GLuint nextVertexBinding = 0;
  gl::GLuint nextPixelBinding = 16;

  for (gl::GLuint block = 0; block < static_cast<gl::GLuint>(blockCount); ++block)
  {
    gl::GLint referencedByVertex = 0;
    gl::GLint referencedByPixel = 0;
    gl::GetActiveUniformBlockiv(m_program, block, gl::UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER, &referencedByVertex);
    gl::GetActiveUniformBlockiv(m_program, block, gl::UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER, &referencedByPixel);

    gl::GLuint binding = 0;
    if (referencedByVertex != 0)
      binding = nextVertexBinding++;
    else if (referencedByPixel != 0)
      binding = nextPixelBinding++;

    gl::UniformBlockBinding(m_program, block, binding);
  }

  // Sampler uniforms default to texture unit zero. Assign consecutive units
  // in linked-program reflection order to support multiple bound textures.
  gl::GLint uniformCount = 0;
  gl::GLint maxNameLength = 0;
  gl::GetProgramiv(m_program, gl::ACTIVE_UNIFORMS, &uniformCount);
  gl::GetProgramiv(m_program, gl::ACTIVE_UNIFORM_MAX_LENGTH, &maxNameLength);
  std::vector<char> name(static_cast<size_t>(maxNameLength > 1 ? maxNameLength : 1));
  gl::GLint textureUnit = 0;

  for (gl::GLuint uniform = 0; uniform < static_cast<gl::GLuint>(uniformCount); ++uniform)
  {
    gl::GLsizei written = 0;
    gl::GLint arraySize = 0;
    gl::GLenum type = 0;
    gl::GetActiveUniform(m_program, uniform, static_cast<gl::GLsizei>(name.size()),
                         &written, &arraySize, &type, name.data());

    if (!IsSamplerType(type))
      continue;

    const gl::GLint location = gl::GetUniformLocation(m_program, name.data());
    if (location >= 0)
      gl::Uniform1i(location, textureUnit++);
  }
}

void CPipeline::DrawIndexed(uint32_t indexCount)
{
  const TResult result = EnsureProgram();
  if (result.IsError())
  {
    CGE_ERROR(result.GetText());
    return;
  }

  gl::GLenum primitive = gl::TRIANGLES;
  switch (m_topology)
  {
    case EVertexTopology::PointList:     primitive = gl::POINTS; break;
    case EVertexTopology::LineList:      primitive = gl::LINES; break;
    case EVertexTopology::LineStrip:     primitive = gl::LINE_STRIP; break;
    case EVertexTopology::TriangleList:  primitive = gl::TRIANGLES; break;
    case EVertexTopology::TriangleStrip: primitive = gl::TRIANGLE_STRIP; break;
    default:
      CGE_ERROR("OpenGL: invalid vertex topology.");
      return;
  }

  gl::DrawElements(primitive, static_cast<gl::GLsizei>(indexCount), gl::UNSIGNED_INT, nullptr);
}
}
