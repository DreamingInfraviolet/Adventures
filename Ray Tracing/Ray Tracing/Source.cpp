#ifdef WIN32
#include <SDL.h>
#elif
#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include <SDL_ttf.h>
#endif
#include <iostream>
#include <vector>
#include <string>
#include <cstdio>

#include "matrixd.h"
using namespace math;
#include "timer.h"
#include "maths.h"
#include "file.h"
#include "geometry.h"
#include "renderthreadpool.h"
#include "Descriptors.h"
#include "world.h"
#include "display.h"
#include "system.h"

typedef unsigned int uint;


int main(int argc, char **argv)
{
	Descriptors descriptors;
	descriptors.displayDesc.screenw = 800;
	descriptors.displayDesc.screenh = 600;

	descriptors.renderDesc.fov = 90;
	descriptors.renderDesc.renderBlockSize = 100;

	System system;
	if (!system.initialise(&descriptors))
		return 1;

	system.run();

	SDL_Delay(30000);
	system.shutdown();
}