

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

int NewX = 0, NewY = 0; //New processed file coordintes.


//Image loading function.
SDL_Surface *load_image (std::string filename)
{
SDL_Surface* workingImage = NULL;
SDL_Surface* optimisedImage = NULL;

workingImage = SDL_LoadBMP (filename.c_str());

if (workingImage != NULL)
optimisedImage = SDL_DisplayFormat (workingImage);

SDL_FreeSurface (workingImage);

Uint32 colourkey = SDL_MapRGB (optimisedImage->format, 0xff, 0xff,0xff);
SDL_SetColorKey (optimisedImage, SDL_SRCCOLORKEY, colourkey);

return optimisedImage;

//For chess:

}


inline void ToRGB (Uint& colour, Uint8& r, Uint8& g, Uint8& b, SDL_Surface* surface = screen) 
{SDL_GetRGB(colour, surface->format, &r, &g, &b);}

template <typename CType>

inline Uint FromRGB (CType r, CType g, CType b, SDL_Surface* surface = screen)
{return SDL_MapRGB (surface -> format, (Uint8)r, (Uint8)g, (Uint8)b);}



inline void apply_surface (int x, int y, SDL_Surface* source, SDL_Surface* destination = screen)
	{
SDL_Rect offset;
offset.x = x;
offset.y = y;

	SDL_BlitSurface (source, NULL, destination, &offset);
	}

inline void drawFigure(int x, int y, SDL_Surface* source, SDL_Surface* destination = screen)
	{
SDL_Rect offset;
offset.x = x*75;
offset.y = y*75;

	SDL_BlitSurface (source, NULL, destination, &offset);
	}

void start () {
SDL_Init (SDL_INIT_VIDEO);
}



template <typename CType>



inline Uint GetPixel (CType x_, CType y_, SDL_Surface *surface = screen)
{ int x = (int)x_, y = (int)y_;
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to retrieve */
	Uint8 *p = (Uint8 *) surface->pixels + y * surface->pitch + x * bpp;

	switch (bpp)
	{
		case 1:
			return *p;
		case 2:
			return *(Uint16 *) p;
		case 3:
			if(SDL_BYTEORDER == SDL_BIG_ENDIAN)
				return p[0] << 16 | p[1] << 8 | p[2];
			else
				return p[0] | p[1] << 8 | p[2] << 16;
		case 4:
			return *(Uint32 *) p;
		default:
			return 0;	/* shouldn't happen, but avoids warnings */
	}
}
template <typename CType>

inline void GetPixel (CType x_, CType y_, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
{int x = (int)x_, y = (int)y_;
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to retrieve */
	Uint8 *p = (Uint8 *) surface->pixels + y * surface->pitch + x * bpp;

Uint temp;

	switch (bpp)
	{
		case 1:
		temp = *p;
			ToRGB (temp, r, g, b, surface);
			break;
		case 2:
		temp = *(Uint16 *) p;
			ToRGB ( temp,  r, g, b, surface);
			break;
		case 3:
			if 
			(SDL_BYTEORDER == SDL_BIG_ENDIAN)
			{
			temp =  p[0] << 16 | p[1] << 8 | p[2];
				ToRGB (temp  , r, g, b, surface);
			}
			else
			{
			temp = p[0] | p[1] << 8 | p[2] << 16;
			ToRGB (temp , r, g, b, surface);
			}
			break;
		case 4:
		temp = *(Uint32 *) p;
			ToRGB (temp, r, g, b, surface);
			break;
	}
}







////////////////////////////////SET PIXEL////////////////////////////////////

template <typename CType>

inline void SetPixel (CType x_, CType y_, Uint color, SDL_Surface * surface = screen)
{int x = (int)x_, y = (int)y_;
if (x < 0) x*= -1;
if (y < 0) y*= -1;

if (x >= SCREEN_HEIGHT) x = SCREEN_HEIGHT-1;
if (y >= SCREEN_WIDTH) y = SCREEN_WIDTH-1;


    Uint8 * pixel = (Uint8*)surface->pixels;
    pixel += (y * surface->pitch) + (x * sizeof(Uint32));
    *((Uint32*)pixel) = color;
}

template <typename CType>
inline void SetPixel (CType x_, CType y_, Uint8 r, Uint8 g, Uint8 b, SDL_Surface * surface = screen)
{int x = (int)x_, y = (int)y_;
if (x < 0) x*= -1;
if (y < 0) y*= -1;

if (x >= SCREEN_HEIGHT) x = SCREEN_HEIGHT-1;
if (y >= SCREEN_WIDTH) y = SCREEN_WIDTH-1;

Uint color =  FromRGB (r, g, b, surface);

    Uint8 * pixel = (Uint8*)surface->pixels;
    pixel += (y * surface->pitch) + (x * sizeof(Uint32));
    *((Uint32*)pixel) = color;


}





inline unsigned char ColourDifference (unsigned char a, unsigned char b)

{
	int container = int (a) - int (b);
	if (container < 0) container *= -1;
	
	return Uint8 (container);
}

//Moves x/y appropriately across square.
void MoveCoord (Uint& x, Uint& y, int width = SCREEN_WIDTH, int height = SCREEN_HEIGHT)

{
			if (y < height- 1) y++;
			else {y = 0; x++;}
}

inline void MoveCoord (int& x, int& y, int width = SCREEN_WIDTH, int height = SCREEN_HEIGHT)

{

			if (y < height - 1) y++;
			else {y = 0; x++;}
}

inline void MoveCoord (double& x, double& y, int width = SCREEN_WIDTH, int height = SCREEN_HEIGHT)

{

			if (y < height - 1) y++;
			else {y = 0; x++;}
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