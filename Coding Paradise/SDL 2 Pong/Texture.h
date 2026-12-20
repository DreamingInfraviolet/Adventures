#pragma once
#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include <iostream>

class Texture
{
	private:
	public:
	SDL_Texture* texture = NULL;
	SDL_Rect rect;
	
	Texture ();
	Texture (const char path []);
	~Texture ();
	
	bool fromText (const std::string& text, SDL_Color color);
	bool fromBMP (const char path[], SDL_Color* colorKey = NULL);
	void clear ();
	void draw (bool ignoreRect = false);
};