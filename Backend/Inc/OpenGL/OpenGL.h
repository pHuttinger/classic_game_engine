#pragma once

#include <windows.h>
#include <GL/gl.h>
#include <cstddef>
#include <string>

#pragma comment(lib, "opengl32.lib")

namespace cge::rhi::opengl::gl
{
using GLenum = ::GLenum;
using GLboolean = ::GLboolean;
using GLbitfield = ::GLbitfield;
using GLint = ::GLint;
using GLsizei = ::GLsizei;
using GLuint = ::GLuint;
using GLfloat = ::GLfloat;
using GLsizeiptr = std::ptrdiff_t;
using GLintptr = std::ptrdiff_t;
using GLchar = char;

constexpr GLenum ARRAY_BUFFER = 0x8892;
constexpr GLenum ELEMENT_ARRAY_BUFFER = 0x8893;
constexpr GLenum UNIFORM_BUFFER = 0x8A11;
constexpr GLenum STATIC_DRAW = 0x88E4;
constexpr GLenum DYNAMIC_DRAW = 0x88E8;
constexpr GLenum VERTEX_SHADER = 0x8B31;
constexpr GLenum FRAGMENT_SHADER = 0x8B30;
constexpr GLenum COMPILE_STATUS = 0x8B81;
constexpr GLenum LINK_STATUS = 0x8B82;
constexpr GLenum INFO_LOG_LENGTH = 0x8B84;
constexpr GLenum ACTIVE_UNIFORMS = 0x8B86;
constexpr GLenum ACTIVE_UNIFORM_MAX_LENGTH = 0x8B87;
constexpr GLenum ACTIVE_UNIFORM_BLOCKS = 0x8A36;
constexpr GLenum UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER = 0x8A44;
constexpr GLenum UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER = 0x8A46;
constexpr GLenum SAMPLER_1D = 0x8B5D;
constexpr GLenum SAMPLER_2D = 0x8B5E;
constexpr GLenum SAMPLER_3D = 0x8B5F;
constexpr GLenum SAMPLER_CUBE = 0x8B60;
constexpr GLenum SAMPLER_1D_SHADOW = 0x8B61;
constexpr GLenum SAMPLER_2D_SHADOW = 0x8B62;
constexpr GLenum SAMPLER_2D_ARRAY = 0x8DC1;
constexpr GLenum INT_SAMPLER_2D = 0x8DCA;
constexpr GLenum UNSIGNED_INT_SAMPLER_2D = 0x8DD2;
constexpr GLenum TEXTURE0 = 0x84C0;
constexpr GLenum TEXTURE_2D = 0x0DE1;
constexpr GLenum TEXTURE_MIN_FILTER = 0x2801;
constexpr GLenum TEXTURE_MAG_FILTER = 0x2800;
constexpr GLenum TEXTURE_WRAP_S = 0x2802;
constexpr GLenum TEXTURE_WRAP_T = 0x2803;
constexpr GLenum LINEAR = 0x2601;
constexpr GLenum LINEAR_MIPMAP_LINEAR = 0x2703;
constexpr GLenum REPEAT = 0x2901;
constexpr GLenum RGBA = 0x1908;
constexpr GLenum RGB = 0x1907;
constexpr GLenum RG = 0x8227;
constexpr GLenum RED = 0x1903;
constexpr GLint RGBA8 = 0x8058;
constexpr GLint RGB8 = 0x8051;
constexpr GLint RG8 = 0x822B;
constexpr GLint R8 = 0x8229;
constexpr GLenum DEPTH24_STENCIL8 = 0x88F0;
constexpr GLenum DEPTH_STENCIL = 0x84F9;
constexpr GLenum UNSIGNED_INT_24_8 = 0x84FA;
constexpr GLenum FRAMEBUFFER = 0x8D40;
constexpr GLenum COLOR_ATTACHMENT0 = 0x8CE0;
constexpr GLenum DEPTH_STENCIL_ATTACHMENT = 0x821A;
constexpr GLenum FRAMEBUFFER_COMPLETE = 0x8CD5;
constexpr GLenum NONE = 0;
constexpr GLenum COLOR_BUFFER_BIT = 0x00004000;
constexpr GLenum DEPTH_BUFFER_BIT = 0x00000100;
constexpr GLenum STENCIL_BUFFER_BIT = 0x00000400;
constexpr GLenum DEPTH_TEST = 0x0B71;
constexpr GLenum CULL_FACE = 0x0B44;
constexpr GLenum BACK = 0x0405;
constexpr GLenum FRONT = 0x0404;
constexpr GLenum CW = 0x0900;
constexpr GLenum CCW = 0x0901;
constexpr GLenum FRONT_AND_BACK = 0x0408;
constexpr GLenum FILL = 0x1B02;
constexpr GLenum LINE = 0x1B01;
constexpr GLenum UNPACK_ALIGNMENT = 0x0CF5;
constexpr GLenum VERSION = 0x1F02;
constexpr GLenum MAJOR_VERSION = 0x821B;
constexpr GLenum MINOR_VERSION = 0x821C;
constexpr GLenum FLOAT = 0x1406;
constexpr GLenum UNSIGNED_INT = 0x1405;
constexpr GLenum UNSIGNED_BYTE = 0x1401;
constexpr GLenum TRIANGLES = 0x0004;
constexpr GLenum TRIANGLE_STRIP = 0x0005;
constexpr GLenum LINES = 0x0001;
constexpr GLenum LINE_STRIP = 0x0003;
constexpr GLenum POINTS = 0x0000;

#define CGE_GL_FUNCTIONS(X) \
 X(void, GenBuffers, (GLsizei, GLuint*)) \
 X(void, DeleteBuffers, (GLsizei, const GLuint*)) \
 X(void, BindBuffer, (GLenum, GLuint)) \
 X(void, BufferData, (GLenum, GLsizeiptr, const void*, GLenum)) \
 X(void, BufferSubData, (GLenum, GLintptr, GLsizeiptr, const void*)) \
 X(void, BindBufferBase, (GLenum, GLuint, GLuint)) \
 X(void, GenVertexArrays, (GLsizei, GLuint*)) \
 X(void, DeleteVertexArrays, (GLsizei, const GLuint*)) \
 X(void, BindVertexArray, (GLuint)) \
 X(void, EnableVertexAttribArray, (GLuint)) \
 X(void, VertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void*)) \
 X(void, VertexAttribIPointer, (GLuint, GLint, GLenum, GLsizei, const void*)) \
 X(GLuint, CreateShader, (GLenum)) \
 X(void, ShaderSource, (GLuint, GLsizei, const GLchar* const*, const GLint*)) \
 X(void, CompileShader, (GLuint)) \
 X(void, GetShaderiv, (GLuint, GLenum, GLint*)) \
 X(void, GetShaderInfoLog, (GLuint, GLsizei, GLsizei*, GLchar*)) \
 X(void, DeleteShader, (GLuint)) \
 X(GLuint, CreateProgram, ()) \
 X(void, AttachShader, (GLuint, GLuint)) \
 X(void, LinkProgram, (GLuint)) \
 X(void, GetProgramiv, (GLuint, GLenum, GLint*)) \
 X(void, GetProgramInfoLog, (GLuint, GLsizei, GLsizei*, GLchar*)) \
 X(void, DeleteProgram, (GLuint)) \
 X(void, UseProgram, (GLuint)) \
 X(void, GetActiveUniform, (GLuint, GLuint, GLsizei, GLsizei*, GLint*, GLenum*, GLchar*)) \
 X(GLint, GetUniformLocation, (GLuint, const GLchar*)) \
 X(void, Uniform1i, (GLint, GLint)) \
 X(void, GetActiveUniformBlockiv, (GLuint, GLuint, GLenum, GLint*)) \
 X(void, UniformBlockBinding, (GLuint, GLuint, GLuint)) \
 X(void, GenTextures, (GLsizei, GLuint*)) \
 X(void, DeleteTextures, (GLsizei, const GLuint*)) \
 X(void, BindTexture, (GLenum, GLuint)) \
 X(void, TexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*)) \
 X(void, TexParameteri, (GLenum, GLenum, GLint)) \
 X(void, GenerateMipmap, (GLenum)) \
 X(void, PixelStorei, (GLenum, GLint)) \
 X(void, ActiveTexture, (GLenum)) \
 X(void, GenSamplers, (GLsizei, GLuint*)) \
 X(void, DeleteSamplers, (GLsizei, const GLuint*)) \
 X(void, SamplerParameteri, (GLuint, GLenum, GLint)) \
 X(void, BindSampler, (GLuint, GLuint)) \
 X(void, GenFramebuffers, (GLsizei, GLuint*)) \
 X(void, DeleteFramebuffers, (GLsizei, const GLuint*)) \
 X(void, BindFramebuffer, (GLenum, GLuint)) \
 X(void, FramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint)) \
 X(GLenum, CheckFramebufferStatus, (GLenum)) \
 X(void, DrawBuffers, (GLsizei, const GLenum*)) \
 X(void, DrawBuffer, (GLenum)) \
 X(void, ReadBuffer, (GLenum)) \
 X(void, Viewport, (GLint, GLint, GLsizei, GLsizei)) \
 X(void, ClearColor, (GLfloat, GLfloat, GLfloat, GLfloat)) \
 X(void, Clear, (GLbitfield)) \
 X(void, Enable, (GLenum)) \
 X(void, Disable, (GLenum)) \
 X(void, CullFace, (GLenum)) \
 X(void, FrontFace, (GLenum)) \
 X(void, PolygonMode, (GLenum, GLenum)) \
 X(void, DrawElements, (GLenum, GLsizei, GLenum, const void*)) \
 X(void, GetIntegerv, (GLenum, GLint*))

#define CGE_DECLARE_GL(returnType, name, args) \
 using PFN_##name = returnType (APIENTRY*) args; \
 extern PFN_##name name;
CGE_GL_FUNCTIONS(CGE_DECLARE_GL)
#undef CGE_DECLARE_GL

bool LoadFunctions();
std::string GetLastError();
}
