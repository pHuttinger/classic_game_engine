#include "../../Inc/OpenGL/OpenGLInstance.h"
#include "../../Inc/OpenGL/OpenGLPipeline.h"
#include "../../Inc/OpenGL/OpenGLSurface.h"
#include "../../Inc/OpenGL/OpenGLRenderTarget.h"
#include "../../Inc/OpenGL/OpenGLDepthBuffer.h"
#include "../../Inc/OpenGL/OpenGLPixelShader.h"
#include "../../Inc/OpenGL/OpenGLVertexShader.h"
#include "../../Inc/OpenGL/OpenGLSampler.h"
#include "../../Inc/OpenGL/OpenGLBuffer.h"
#include "../../Inc/OpenGL/OpenGLVertexDescriptor.h"
#include "../../Inc/OpenGL/OpenGLTexture.h"
#include "../../Inc/OpenGL/OpenGLRasterizerState.h"

namespace cge::rhi::opengl
{
namespace
{
using WglCreateContextAttribsARB = HGLRC (WINAPI*)(HDC, HGLRC, const int*);
constexpr int WGL_CONTEXT_MAJOR_VERSION_ARB = 0x2091;
constexpr int WGL_CONTEXT_MINOR_VERSION_ARB = 0x2092;
constexpr int WGL_CONTEXT_PROFILE_MASK_ARB = 0x9126;
constexpr int WGL_CONTEXT_CORE_PROFILE_BIT_ARB = 0x00000001;
}

CInstance::~CInstance()
{
  if (m_context != nullptr)
  {
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(m_context);
    m_context = nullptr;
  }

  if (m_hdc != nullptr && m_hwnd != nullptr)
  {
    ReleaseDC(m_hwnd, m_hdc);
    m_hdc = nullptr;
  }
}

TResult CInstance::Create(const TCreateInfo& createInfo)
{
  if (createInfo.m_hwnd == nullptr)
    return TResult::Error("OpenGL backend requires a valid HWND.");

  m_hwnd = createInfo.m_hwnd;
  m_hdc = GetDC(m_hwnd);
  if (m_hdc == nullptr)
    return TResult::Error("OpenGL: GetDC failed.");

  PIXELFORMATDESCRIPTOR pixelFormatDesc{};
  pixelFormatDesc.nSize = sizeof(PIXELFORMATDESCRIPTOR);
  pixelFormatDesc.nVersion = 1;
  pixelFormatDesc.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
  pixelFormatDesc.iPixelType = PFD_TYPE_RGBA;
  pixelFormatDesc.cColorBits = 32;
  pixelFormatDesc.cDepthBits = 24;
  pixelFormatDesc.cStencilBits = 8;
  pixelFormatDesc.iLayerType = PFD_MAIN_PLANE;

  const int pixelFormat = ChoosePixelFormat(m_hdc, &pixelFormatDesc);
  if (pixelFormat == 0 || !SetPixelFormat(m_hdc, pixelFormat, &pixelFormatDesc))
    return TResult::Error("OpenGL: could not configure the window pixel format.");

  HGLRC bootstrapContext = wglCreateContext(m_hdc);
  if (bootstrapContext == nullptr || !wglMakeCurrent(m_hdc, bootstrapContext))
    return TResult::Error("OpenGL: failed to create the temporary WGL context.");

  auto createContextAttribs = reinterpret_cast<WglCreateContextAttribsARB>(
    wglGetProcAddress("wglCreateContextAttribsARB"));

  if (createContextAttribs == nullptr)
  {
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(bootstrapContext);
    return TResult::Error("OpenGL: WGL_ARB_create_context is unavailable; OpenGL 3.3 Core cannot be requested.");
  }

  const int contextAttributes[] =
  {
    WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
    WGL_CONTEXT_MINOR_VERSION_ARB, 3,
    WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
    0
  };

  m_context = createContextAttribs(m_hdc, nullptr, contextAttributes);
  wglMakeCurrent(nullptr, nullptr);
  wglDeleteContext(bootstrapContext);

  if (m_context == nullptr || !wglMakeCurrent(m_hdc, m_context))
    return TResult::Error("OpenGL: failed to create or activate an OpenGL 3.3 Core context.");

  if (!gl::LoadFunctions())
    return TResult::Error(gl::GetLastError());

  GLint major = 0;
  GLint minor = 0;
  gl::GetIntegerv(gl::MAJOR_VERSION, &major);
  gl::GetIntegerv(gl::MINOR_VERSION, &minor);
  if (major < 3 || (major == 3 && minor < 3))
    return TResult::Error("OpenGL: the active context is older than OpenGL 3.3.");

  gl::Enable(gl::DEPTH_TEST);
  return TResult::Okay();
}

std::unique_ptr<IPipeline> CInstance::CreatePipeline()
{
  return std::make_unique<CPipeline>(*this);
}

TResult CInstance::CreateSurface(const TSurfaceCreateInfo& info, std::unique_ptr<ISurface>& out)
{
  out = std::make_unique<CSurface>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateRenderTarget(const TRenderTargetCreateInfo& info, std::unique_ptr<IRenderTarget>& out)
{
  out = std::make_unique<CRenderTarget>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateDepthBuffer(const TDepthBufferCreateInfo& info, std::unique_ptr<IDepthBuffer>& out)
{
  out = std::make_unique<CDepthBuffer>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreatePixelShader(const TPixelShaderCreateInfo& info, std::unique_ptr<IPixelShader>& out)
{
  out = std::make_unique<CPixelShader>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateVertexShader(const TVertexShaderCreateInfo& info, std::unique_ptr<IVertexShader>& out)
{
  out = std::make_unique<CVertexShader>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateSampler(std::unique_ptr<ISampler>& out)
{
  out = std::make_unique<CSampler>(*this);
  return out->Initialize();
}

TResult CInstance::CreateBuffer(const TBufferCreateInfo& info, std::unique_ptr<IBuffer>& out)
{
  out = std::make_unique<CBuffer>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateVertexDescriptor(const TVertexDescriptorCreateInfo& info, std::unique_ptr<IVertexDescriptor>& out)
{
  out = std::make_unique<CVertexDescriptor>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateTexture(const TTextureCreateInfo& info, std::unique_ptr<ITexture>& out)
{
  out = std::make_unique<CTexture>(*this);
  return out->Initialize(info);
}

TResult CInstance::CreateRasterizerState(const TRasterizerStateCreateInfo& info, std::unique_ptr<IRasterizerState>& out)
{
  out = std::make_unique<CRasterizerState>(*this);
  return out->Initialize(info);
}

std::string CInstance::GetShaderFilename(const std::string& shaderName)
{
  return "./" + shaderName;
}
}
