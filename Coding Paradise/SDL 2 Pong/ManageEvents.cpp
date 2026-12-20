#include <SDL2/SDL.h>
#include "bar.h"
#include <vector>
#include	<iostream>

extern int screenW, screenH;
enum GameMode
{ menu, game, quit, countdownM };

void ManageEvents(GameMode & mode, Bar * bar1, Bar * bar2)
{
static SDL_Event e;
	switch (mode)
	{
	case game:
		{
			
			static int touchPosY, touchPosX;
			static std::vector < int >leftIDs, rightIDs;

			while (SDL_PollEvent(&e) != 0)
			{

				switch (e.type)
				{
				case SDL_FINGERDOWN:
					if (e.tfinger.x < 0.5)
					{
						bool leftIDFound = false;
						for (int i = 0; i < leftIDs.size(); ++i)
						{
							if (leftIDs[i] == e.tfinger.fingerId)
							{
								leftIDFound = true;
								break;
							}
						}
						if (!leftIDFound)
						{
							leftIDs.push_back(e.tfinger.fingerId);
						}
					}
					else
					{
						bool rightIDFound = false;
						for (int i = 0; i < rightIDs.size(); ++i)
						{
							if (rightIDs[i] == e.tfinger.fingerId)
							{
								rightIDFound = true;
								break;
							}
						}
						if (!rightIDFound)
						{
							rightIDs.push_back(e.tfinger.fingerId);
						}
					}

				case SDL_FINGERMOTION:
					{
						touchPosY = (int)(e.tfinger.y * screenH);
						touchPosX = (int)(e.tfinger.x * screenW);

						// Check which team the finger belongs to
						int fingerLeftRight = -1;
						for (unsigned i = 0; i < leftIDs.size(); ++i)
						{
							if (leftIDs[i] == e.tfinger.fingerId)
							{
								fingerLeftRight = 0;	// If left
								break;
							}
						}
						if (fingerLeftRight == -1)
							for (unsigned i = 0; i < rightIDs.size(); ++i)
							{
								if (rightIDs[i] == e.tfinger.fingerId)
								{
									fingerLeftRight = 1;	// If left
									break;
								}
							}


						if (fingerLeftRight == 0)
						{
							if (touchPosY != 0)	// Weird shiz with da touch
							{
								bar1->setPos(touchPosY);
							}
						}
						else if (fingerLeftRight == 1)
						{
							if (touchPosY != 0)	// Weird shiz with da touch
							{
								bar2->setPos(touchPosY);
							}
						}
					}
					break;

				case SDL_FINGERUP:
					{
						bool done = false;
						for (unsigned i = 0; i < leftIDs.size(); ++i)
						{
							if (leftIDs[i] == e.tfinger.fingerId)
							{
								leftIDs.erase(leftIDs.begin() + i);
								done = true;
								break;
							}
						}
						if (!done)
							for (unsigned i = 0; i < rightIDs.size(); ++i)
							{
								if (rightIDs[i] == e.tfinger.fingerId)
								{
									rightIDs.erase(rightIDs.begin() + i);
									break;
								}
							}
					}

					break;

				default:
					bar1->speed = 0;
					bar2->speed = 0;
				}
			}
		}
	break;

case countdownM:
while (SDL_PollEvent(&e) != 0)
			{

				switch (e.type)
				{
case SDL_KEYDOWN:
if (e.key.keysym.sym == KMOD_MODE) mode = menu;
break;
				}

			}

break;

	case menu:
		{std::cout <<".";
			while (SDL_PollEvent(&e) != 0)
			{

				switch (e.type)
				{
				case SDL_FINGERDOWN:

extern int screenW, screenH;
std::cout << "pressed!";
if (e.tfinger.x*screenW >=20 && e.tfinger.x*screenW <= screenW-20
&& e.tfinger.y*screenH >=20 && e.tfinger.y*screenH <= screenH/2)
{
mode = countdownM;
std::cout << "up!";
}
else if (e.tfinger.x*screenW-20 >= 20 && e.tfinger.x*screenW <= screenW
&& e.tfinger.y*screenH >= screenH/2+20 && e.tfinger.y*screenH <= screenH)
{
mode = quit;
}

					break;

				}
			}

		}
	}

}