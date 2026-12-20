#pragma once
#include "texture.h"
#include <SDL2/SDL.h>

class Bar
{
	private:
	int screenWidth, screenHeight;


	
	public:	
	Bar (int screenx, int screeny, bool team);
	Texture texture;
	void setPos (int height);
	void draw ();
	void reset ();
    bool checkIntersection (SDL_Rect* rect);

int speed = 0;
};