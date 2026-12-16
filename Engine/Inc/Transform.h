//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include <Common/Inc/Common.h>

namespace cge
{
class CTransform final
{
public:

  CTransform();

  glm::vec3& GetPosition() { return m_position; };
  glm::quat& GetRotation() { return m_rotation; };
  glm::vec3& GetScale()    { return m_scale;    };

  const glm::vec3& GetPositionConst() const { return m_position; };
  const glm::quat& GetRotationConst() const { return m_rotation; };
  const glm::vec3& GetScaleConst()    const { return m_scale;    };

  void SetPosition(const glm::vec3& position) { m_position = position; };
  void SetRotation(const glm::quat& rotation) { m_rotation = rotation; };
  void SetScale   (const glm::vec3& scale)    { m_scale    = scale;    };

  void Set(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& scale);
  void Rotate(const float degrees, const glm::vec3& angle);
  glm::mat4 GetModelMatrix();

private:

  glm::vec3 m_position;
  glm::quat m_rotation;
  glm::vec3 m_scale;
};
}
