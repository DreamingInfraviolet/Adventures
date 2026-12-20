#pragma once

class System;
System *systemptr = nullptr;

class System
{
private:
	Display display;
	File file;
	bool running;

public:


	System()
	{
		systemptr = this;
	}
	bool initialise(Descriptors* desc)
	{
		if (!file.initialise())
			return false;
		if (!display.initialise(desc))
			return false;
		running = true;
		return true;
	}

	void shutdown()
	{
		display.shutdown();
		file.shutdown();
		systemptr = nullptr;
	}

	void run()
	{
		while (running)
		{
			START_TIMER

			display.frame();

			END_TIMER_DURATION
			display.finalisePixelDraw();
			display.drawText(std::string("Time Spent (s):") + toString(duration), 2, 3);
			display.flip();
			stop(); //run only once
		}
	}

	void stop()
	{
		running = false;
	}
};