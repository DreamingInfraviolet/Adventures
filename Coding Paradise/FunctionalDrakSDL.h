

#ifndef DRAKSDL
#define DRAKSDL

typedef int typeTri;
typedef int typeZ;

#include "SDL/SDL.h"
#include <string>
#include <math.h>
#include "VectorDrak.h"
#include "MathDrak.h"

#include <fstream>
using namespace std;
ofstream Log;




//Screen attributes.
#define SCREEN_HEIGHT 1200
#define SCREEN_WIDTH 1920
unsigned const SCREEN_BPP = 32;
int RenderInterval = 10; //refreshes every m horizontal pixels


typedef unsigned int Uint;



//Surfaces to be used.
SDL_Surface *image = NULL;
SDL_Surface *screen = NULL;
 
template <typename CType>

inline Uint FromRGB (CType r, CType g, CType b, SDL_Surface* surface = screen)
{return SDL_MapRGB (surface -> format, (Uint8)r, (Uint8)g, (Uint8)b);}


void start () {SDL_Init (SDL_INIT_VIDEO);}



////////////////////////////////SET PIXEL////////////////////////////////////

template <typename CType>

inline void SetPixel (CType x, CType y, Uint8 r, Uint8 g, Uint8 b, SDL_Surface * surface = screen)
{
	y*=-1;
y+= SCREEN_HEIGHT/2;
Log <<	y	<<	"   	";
if (y>SCREEN_HEIGHT) y = SCREEN_HEIGHT-1;
if (y<0) y = 0;
Log <<	y<<"\n";

Uint color =  FromRGB (r, g, b, surface);

    Uint8 * pixel = (Uint8*)surface->pixels;
    pixel += (y * surface->pitch) + (x * sizeof(Uint32));
    *((Uint32*)pixel) = color;
}




template <class t>
void iround (t number)
{
return (int(number) > (number - 0.5)) ? int(number):int(number++);
}

template <class t>
t max( t x, t y, t z)
{
if           (x >= y && x > z) return x;
else if  (y >= z == y>x)    return y;
else                                   return z;
}

template <class t>
t min (t x, t y, t z)
{
if           (x <= y && x < z) return x;
else if  (y <= z == y<x)    return y;
else                                   return z;
}



#endif