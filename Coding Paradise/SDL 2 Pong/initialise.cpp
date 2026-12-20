#include <SDL2/SDL.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>

#include	<iostream>

using namespace std;


bool initialise(SDL_Renderer * &renderer, SDL_Window * &window)
{
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
	{
		cerr << "Could not initialise SDL! : " << SDL_GetError();
		return false;
	}

	if (TTF_Init() == -1)
	{
		cout << "Could not initialise TTF library! : " << TTF_GetError();
		return false;
	}

	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 1, 2048) < 0)
	{
		cout << "Could not initialise Mixer library!1 : " << Mix_GetError();
		return false;
	}

	window = NULL;
	window =
		SDL_CreateWindow("Yo!", SDL_WINDOWPOS_UNDEFINED,
						 SDL_WINDOWPOS_UNDEFINED, 0, 0,
						 SDL_WINDOW_FULLSCREEN_DESKTOP);

	if (window == NULL)
	{
		cerr << "Could not initialise window! : " << SDL_GetError();
		return false;
	}

	extern int screenW, screenH;
	SDL_GetWindowSize(window, &screenW, &screenH);

	renderer =
		SDL_CreateRenderer(window, -1,
						   SDL_RENDERER_ACCELERATED |
						   SDL_RENDERER_PRESENTVSYNC);
	if (renderer == NULL)
	{
		cerr << "Could not initialise renderer!";
		return false;
	}

	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 500);

	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(renderer, 1900, 1200);


	return true;
}