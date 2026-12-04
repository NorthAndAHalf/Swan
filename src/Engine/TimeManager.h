#pragma once
#include "GLFW/glfw3.h"

class TimeManager
{
public:
	TimeManager();
	void UpdateTime();
	double GetDeltaTime() const { return m_DeltaTime; }
	double GetTime() const { return glfwGetTime(); }

private:
	double m_CurrentFrameTime;
	double m_PreviousFrameTime;
	double m_DeltaTime;
	bool   m_IsFirstFrame;
};