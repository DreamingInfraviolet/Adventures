#include "SDL.h"
#include "SDL_mixer.h"
#include <string>
#include <math.h>
#include <fstream>
#include <vector>
#include <time.h>

#include "FunctionalDrakSDL.h"
using namespace std;


typedef unsigned int Uint;



int f (int x)
{
	return -sin(x)*90;
}

int main(int argc, char *argv[])
{

	// Initialise video.
	 	SDL_Init (SDL_INIT_VIDEO| SDL_INIT_AUDIO);
	Log.open("log.txt", std::ofstream::trunc);
	Log << "\n\n";
	screen =
		SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP,
						 SDL_SWSURFACE);
	if (screen == NULL)
		return 2;

///
 



	SDL_Event event;
	// ///////////////////////////////////////////////////////
	Uint8 r = 255;
	Uint8 g = 200;
	Uint8 b = 10;
	// 
	while (true)				// main game loop
	{


		SDL_LockSurface(screen);
		SDL_FillRect(screen, NULL, 0x000000);


		if (SDL_PollEvent(&event))
		{
			if (event.type == SDL_KEYDOWN)
			{
				switch (event.key.keysym.sym)
				{
				case SDLK_RIGHT:
					// 
					// 
					break;
				}

			}
		}

	for (int x = 0; x < SCREEN_WIDTH; x++)
	{
 int t = f(x);
int next = f(x+1);
do 
{
		SetPixel (x, t, r,g,b);
t += (t>next) ? -1:1;
}
while (t != next);

	}




		SDL_UnlockSurface(screen);



		SDL_Flip(screen);

	}							// end of main loop










	//////////////////////////////////////////////////////////
	Log.close();
	SDL_Delay(50);
	SDL_Quit();
	return 0;
}