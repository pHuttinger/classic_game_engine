#pragma once

#include "../../Inc/OpenGL/OpenGL.h"
#include <fstream>
#include <sstream>

namespace cge::rhi::opengl::detail
{
inline TResult CompileShader(gl::GLenum stage, const std::string& filename, gl::GLuint& shader)
{
  std::ifstream input(filename, std::ios::binary);
  if (!input)
    return TResult::Error("OpenGL: could not open GLSL shader file: " + filename);

  std::ostringstream stream;
  stream << input.rdbuf();
  const std::string source = stream.str();
  if (source.empty())
    return TResult::Error("OpenGL: GLSL shader file is empty: " + filename);

  const char* sourcePointer = source.c_str();
  shader = gl::CreateShader(stage);
  if (shader == 0)
    return TResult::Error("OpenGL: glCreateShader failed.");

  gl::ShaderSource(shader, 1, &sourcePointer, nullptr);
  gl::CompileShader(shader);

  gl::GLint compiled = 0;
  gl::GetShaderiv(shader, gl::COMPILE_STATUS, &compiled);
  if (compiled == 0)
  {
    gl::GLint logLength = 0;
    gl::GetShaderiv(shader, gl::INFO_LOG_LENGTH, &logLength);
    std::string log(static_cast<size_t>(logLength > 1 ? logLength : 1), '\0');
    gl::GetShaderInfoLog(shader, logLength, nullptr, log.data());
    gl::DeleteShader(shader);
    shader = 0;
    return TResult::Error("OpenGL GLSL compilation failed (" + filename + "): " + log);
  }

  return TResult::Okay();
}

inline std::string WithExtension(std::string filename, const char* extension)
{
  const auto slash = filename.find_last_of("/\\");
  const auto dot = filename.find_last_of('.');
  if (dot == std::string::npos || (slash != std::string::npos && dot < slash))
    filename += extension;
  return filename;
}
}
