#pragma once

#include "glm/vec3.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/quaternion.hpp"

class Camera
{
public:
	Camera(float fov, float aspect, float nearPlane, float farPlane);

	glm::mat4 GetVPMatrix() const;

	glm::vec3 GetUp() const;
	glm::vec3 GetForward() const;
	glm::vec3 GetRight() const;

	void SetPosition(const glm::vec3& pos);
	const glm::vec3& GetPosition() { return m_Position; }
	void SetAspect(float aspect);

	void Translate(const glm::vec3& offset);
	void Rotate(float yaw, float pitch);
	void SetRotation(float angle, const glm::vec3& axis);
	void SetEulerAngles(float pitch, float yaw, float roll);
	const glm::quat& GetRotation() { return m_Rotation; }

private:
	float m_Fov;
	float m_Aspect;
	float m_NearPlane;
	float m_FarPlane;

	glm::mat4 m_Projection;
	glm::vec3 m_Position;
	glm::quat m_Rotation;
};