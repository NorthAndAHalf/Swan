#include "TimeManager.h"

TimeManager::TimeManager()
	: m_CurrentFrameTime(0), m_PreviousFrameTime(0),
	m_DeltaTime(0), m_IsFirstFrame(true)
{
}

void TimeManager::UpdateTime()
{
	m_CurrentFrameTime = glfwGetTime();

	if (m_IsFirstFrame)
	{
		m_DeltaTime = 0.0;
		m_IsFirstFrame = false;
	}
	else
	{
		m_DeltaTime = m_CurrentFrameTime - m_PreviousFrameTime;
	}

	m_PreviousFrameTime = m_CurrentFrameTime;
}