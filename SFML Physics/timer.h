#pragma once
#include <chrono>
class Timer
{
	std::chrono::system_clock::time_point m_startTime;
	std::chrono::system_clock::time_point m_endTime;
	double m_deltaTime;
public:
	Timer();
	//Must be called at the start of every frame
	void beginFrame();
	//Ends the frame, and gives the delta time. 1/microseconds
	float endFrame();
	float deltaTime();
};