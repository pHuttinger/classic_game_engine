#include "../../Inc/OpenGL/OpenGL.h"

namespace cge::rhi::opengl::gl
{
#define CGE_DEFINE_GL(returnType, name, args) PFN_##name name = nullptr;
CGE_GL_FUNCTIONS(CGE_DEFINE_GL)
#undef CGE_DEFINE_GL

namespace
{
std::string g_lastError;

PROC Resolve(const char* functionName)
{
  PROC address = wglGetProcAddress(functionName);
  if (address == nullptr ||
      address == reinterpret_cast<PROC>(0x1) ||
      address == reinterpret_cast<PROC>(0x2) ||
      address == reinterpret_cast<PROC>(0x3) ||
      address == reinterpret_cast<PROC>(-1))
  {
    static HMODULE openGLModule = LoadLibraryW(L"opengl32.dll");
    address = openGLModule ? GetProcAddress(openGLModule, functionName) : nullptr;
  }
  return address;
}
}

bool LoadFunctions()
{
#define CGE_LOAD_GL(returnType, name, args) \
  name = reinterpret_cast<PFN_##name>(Resolve("gl" #name)); \
  if (name == nullptr) \
  { \
    g_lastError = "Could not load OpenGL function gl" #name; \
    return false; \
  }
  CGE_GL_FUNCTIONS(CGE_LOAD_GL)
#undef CGE_LOAD_GL
  return true;
}

std::string GetLastError()
{
  return g_lastError;
}
}
