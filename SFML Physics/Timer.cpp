#include "stdafx.h"
#include "timer.h"


	Timer::Timer()
	{
		m_deltaTime = 0;
	}
	//Must be called at the start of every frame
	void Timer::beginFrame()
	{
		m_startTime = std::chrono::system_clock::now();
	}
	//Ends the frame, and gives the delta time. 1/microseconds
	float Timer::endFrame()
	{
		m_endTime = std::chrono::system_clock::now();

		auto difference = std::chrono::duration_cast<std::chrono::milliseconds>(m_endTime - m_startTime);
		m_deltaTime = (difference.count());
		return m_deltaTime;
	}
	float Timer::deltaTime()
	{
		return m_deltaTime;
	}