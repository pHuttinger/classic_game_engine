#include "../../Inc/OpenGL/OpenGLTexture.h"
#include <Common/Inc/FileSystem/ImageLoader.h>

namespace cge::rhi::opengl
{
CTexture::CTexture(IInstance& instance)
  : m_instance(static_cast<CInstance&>(instance))
{
}

CTexture::~CTexture()
{
  if (m_texture != 0)
    gl::DeleteTextures(1, &m_texture);
}

TResult CTexture::Initialize(const TTextureCreateInfo& info)
{
  filesystem::CImageLoader imageLoader;
  filesystem::TImageData imageData{};
  CGE_TRY(imageLoader.Load(info.m_filename, imageData));

  if (imageData.m_data == nullptr || imageData.m_width <= 0 || imageData.m_height <= 0)
    return TResult::Error("OpenGL: image loader returned invalid image data.");

  GLint internalFormat = 0;
  GLenum format = 0;
  switch (imageData.m_channels)
  {
    case 1: internalFormat = gl::R8;    format = gl::RED;  break;
    case 2: internalFormat = gl::RG8;   format = gl::RG;   break;
    case 3: internalFormat = gl::RGB8;  format = gl::RGB;  break;
    case 4: internalFormat = gl::RGBA8; format = gl::RGBA; break;
    default: return TResult::Error("OpenGL: unsupported image channel count.");
  }

  gl::GenTextures(1, &m_texture);
  gl::BindTexture(gl::TEXTURE_2D, m_texture);
  gl::PixelStorei(gl::UNPACK_ALIGNMENT, 1);
  gl::TexImage2D(gl::TEXTURE_2D, 0, internalFormat,
                 imageData.m_width, imageData.m_height, 0,
                 format, gl::UNSIGNED_BYTE, imageData.m_data);
  gl::GenerateMipmap(gl::TEXTURE_2D);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MIN_FILTER, gl::LINEAR_MIPMAP_LINEAR);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MAG_FILTER, gl::LINEAR);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_WRAP_S, gl::REPEAT);
  gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_WRAP_T, gl::REPEAT);
  gl::BindTexture(gl::TEXTURE_2D, 0);

  if (m_texture == 0)
    return TResult::Error("OpenGL: texture creation failed.");

  return TResult::Okay();
}
}
