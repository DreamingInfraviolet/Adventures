#include "SDL.h"
#include "SDL_mixer.h"
#include <string>
#include <math.h>
#include <fstream>
#include <vector>
#include <time.h>
using namespace std;

//#include "DrakSDL.h"
using namespace std;
ofstream Log;
SDL_Surface *screen = NULL;
// Screen attributes.
#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 600
unsigned const SCREEN_BPP = 32;


typedef unsigned int Uint;





int main(int argc, char *argv[])
{

   SDL_AudioSpec fmt;

    /* Set 16-bit stereo audio at 22Khz */
    fmt.freq = 22050;
    fmt.format = AUDIO_S16;
    fmt.channels = 1;
    fmt.samples = 512;        /* A good value for games */
    fmt.callback = mixaudio;
    fmt.userdata = NULL;



	// Initialise video.
	 	SDL_Init (SDL_INIT_VIDEO| SDL_INIT_AUDIO);
	Log.open("log.txt", std::ofstream::app);
	Log << "\n\n";
	screen =
		SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP,
						 SDL_SWSURFACE);
	if (screen == NULL)
		return 2;

///
  if ( SDL_OpenAudio(&fmt, NULL) < 0 ) return 1;



Mix_Music* music = NULL;

char sample [] = "This is a weird test i wonder how this will sound oh my goodnwsss XDnfkqnfiwebdeo iwerjwbhjdeowqbnswbjwwhboweborebdiownbhfuw dowradgwewdghtuwevwsdvbhswhwbdioqbhra yuiefqiofqidqfadbq";
music= &sample;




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


		SDL_UnlockSurface(screen);



		SDL_Flip(screen);

	}							// end of main loop










	//////////////////////////////////////////////////////////
	Log.close();
	SDL_Delay(50000);
	SDL_Quit();
	return 0;
}