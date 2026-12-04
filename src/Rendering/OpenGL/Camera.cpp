#include "Camera.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

Camera::Camera(float fov, float aspect, float nearPlane, float farPlane)
	: m_Fov(fov), m_Aspect(aspect), m_NearPlane(nearPlane), m_FarPlane(farPlane),
	m_Position(glm::vec3(0.0f)), m_Rotation(glm::quat(glm::vec3(0.0f, 0.0f, 0.0f)))
{
	m_Projection = glm::perspective(m_Fov, m_Aspect, m_NearPlane, m_FarPlane);
}

glm::mat4 Camera::GetVPMatrix() const
{
	glm::mat4 viewMatrix = glm::mat4_cast(glm::conjugate(m_Rotation))
		* glm::translate(glm::mat4(1.0f), -m_Position);

	return m_Projection * viewMatrix;
}

glm::vec3 Camera::GetUp() const
{
	return glm::normalize(m_Rotation * glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::vec3 Camera::GetForward() const
{
	return glm::normalize(m_Rotation * glm::vec3(0.0f, 0.0f, -1.0f));
}

glm::vec3 Camera::GetRight() const
{
	return glm::normalize(m_Rotation * glm::vec3(1.0f, 0.0f, 0.0f));
}

void Camera::SetPosition(const glm::vec3& pos)
{
	m_Position = pos;
}

void Camera::Translate(const glm::vec3& offset)
{
	m_Position += offset;
}

void Camera::Rotate(float yaw, float pitch)
{
    m_Rotation = glm::angleAxis(yaw, glm::vec3(0, 1, 0)) * m_Rotation;
    m_Rotation = m_Rotation * glm::angleAxis(pitch, glm::vec3(1, 0, 0));
    m_Rotation = glm::normalize(m_Rotation);
}

void Camera::SetRotation(float angle, const glm::vec3& axis)
{
	m_Rotation = glm::angleAxis(angle, axis);
}

void Camera::SetEulerAngles(float pitch, float yaw, float roll)
{
	m_Rotation = glm::quat(glm::vec3(pitch, yaw, roll));
}

void Camera::SetAspect(float aspect)
{
	m_Aspect = aspect;
}
