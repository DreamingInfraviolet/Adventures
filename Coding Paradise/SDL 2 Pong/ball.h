#pragma once
#include "vector2d.h"
#include "bar.h"
#include "texture.h"
#include <iostream>
#include "randdrak.h"
#include <SDL2/SDL.h>
#include <SDL_mixer.h>

extern int screenW, screenH;

class Ball
{
	private:
	
static constexpr double frictionMultiplier = 0.05 ;
	static const int size = 40;
	Texture texture;
	Mix_Chunk* sound;
	SDL_Rect targetRect;
	
  
	public:
Vector2d force;
	Ball (int x, int y, const char spritePath [], SDL_Renderer* renderer);
	~Ball ();
	void setForce (double x, double y);
	bool advance (double deltaTime, Bar* bar1, Bar* bar2, int& points1, int& points2);
	void draw ();
	static constexpr double maxSpeed = 6.0, maxSpeedH = 3.0;
};