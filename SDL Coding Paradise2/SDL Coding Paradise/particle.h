#pragma once
#include "matrix.h"

class Particle
{
public:
	float x,y;
	float scalex, scaley;
	int stage;


	Particle ()
	{
		x=0;
		y=0;
		scalex=1;
		scaley=1;
		stage=0;
	}
	Particle (float x_, float y_)
	{
		x=x_;
		y=y_;
		scalex = 1;
		scaley = 1;
		stage=0;
	}
	Particle (float x_, float y_, float scalex_, float scaley_)
	{
		x=x_;
		y=y_;
		scalex=scalex_;
		scaley=scaley_;
		stage=0;
	}
};