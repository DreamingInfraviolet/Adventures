

#ifndef DRAKSDL
#define DRAKSDL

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
SDL_Texture *load_image (std::string filename)
{
SDL_Texture* workingImage = NULL;
SDL_Texture* optimisedImage = NULL;




workingImage = SDL_LoadBMP (filename.c_str());

if (workingImage != NULL)
optimisedImage = SDL_ConvertSurfaceFormat (workingImage, SDL_PIXELFORMAT_RGBA8888, 0);	
return optimisedImage;
}


void ToRGB (Uint& colour, Uint8& r, Uint8& g, Uint8& b, SDL_Surface* surface = screen) 
{SDL_GetRGB(colour, surface->format, &r, &g, &b);}


Uint FromRGB ( Uint& r, Uint& g, Uint& b, SDL_Surface* surface = screen)
{return SDL_MapRGB (surface -> format, r, g, b);}

Uint FromRGB ( Uint8& r, Uint8& g, Uint8& b, SDL_Surface* surface = screen)
{return SDL_MapRGB (surface -> format, r, g, b);}



void apply_surface (SDL_Surface* source, SDL_Surface* destination)

	{
	SDL_BlitSurface (source, NULL, destination, NULL);
	}

void start () {
SDL_Init (SDL_INIT_VIDEO);
}






typedef unsigned int Uint;


#include <string>
#include "SDL/SDL.h"
#include <math.h>
#include "DrakSDL.h"


typedef unsigned int Uint;



Uint GetPixel(int x, int y, SDL_Surface *surface = screen)
{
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


/*
 * Return the pixel value at (x, y) in rgb format
 * NOTE: The surface must be locked before calling this!
 */
void GetPixeli (int x, int y, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
{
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



/*
 * Return the pixel value at (x, y) in SDL format
 * NOTE: The surface must be locked before calling this!
 */
Uint GetPixel (double x_, double y_, SDL_Surface *surface = screen)
{int x = (int)x_, y = (int)y_;
	int bpp = surface->format->BytesPerPixel;
	/* Here pis the address to the pixel we want to retrieve */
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


/*
 * Return the pixel value at (x, y) in rgb format
 * NOTE: The surface must be locked before calling this!
 */
void GetPixel (double x_, double y_, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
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


Uint GetPixelI (int x, int y, SDL_Surface *surface = screen)
{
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


/*
 * Return the pixel value at (x, y) in rgb format
 * NOTE: The surface must be locked before calling this!
 */
void GetPixelI (int x, int y, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
{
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


/*
/*
 * Return the pixel value at (x, y) in SDL format
 * NOTE: The surface must be locked before calling this!
 */
Uint GetPixelU (Uint x_, Uint y_, SDL_Surface *surface = screen)
{int x = (int)x_, y = (int)y_;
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


/*
 * Return the pixel value at (x, y) in rgb format
 * NOTE: The surface must be locked before calling this!
 */
void GetPixelU (Uint x_, Uint y_, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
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

/*
 * Return the pixel value at (x, y) in SDL format
 * NOTE: The surface must be locked before calling this!
 */
Uint GetPixelD (double x_, double y_, SDL_Surface *surface = screen)
{int x = (int)x_, y = (int)y_;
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


/*
 * Return the pixel value at (x, y) in rgb format
 * NOTE: The surface must be locked before calling this!
 */
void GetPixelD (double x_, double y_, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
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



void SetPixel (int x, int y, Uint color, SDL_Surface * surface = screen)
{
if (x < 0) x*= -1;
if (y < 0) y*= -1;


    Uint8 * pixel = (Uint8*)surface->pixels;
    pixel += (y * surface->pitch) + (x * sizeof(Uint32));
    *((Uint32*)pixel) = color;
}

void SetPixel (int x, int y, Uint8 r, Uint8 g, Uint8 b, SDL_Surface * surface = screen)
{
if (x < 0) x*= -1;
if (y < 0) y*= -1;

Uint color =  FromRGB (r, g, b, surface);

    Uint8 * pixel = (Uint8*)surface->pixels;
    pixel += (y * surface->pitch) + (x * sizeof(Uint32));
    *((Uint32*)pixel) = color;


}














unsigned char ColourDifference (unsigned char a, unsigned char b)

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

void MoveCoord (int& x, int& y, int width = SCREEN_WIDTH, int height = SCREEN_HEIGHT)

{

			if (y < height - 1) y++;
			else {y = 0; x++;}
}

void MoveCoord (double& x, double& y, int width = SCREEN_WIDTH, int height = SCREEN_HEIGHT)

{

			if (y < height - 1) y++;
			else {y = 0; x++;}
}

/////////////////////////////////////////////////////////////////////////////////

//Obsolete Rendering Functions:

//Get greyscale

void GetGreyscale ()
{
unsigned char pixel[3]; //colour in RGB.
unsigned char average;

//scroll through x and y
for (int x = 0; x < SCREEN_WIDTH; x ++)
{
	
	for (int y = 0; y < SCREEN_HEIGHT; y ++)
	
	{
		//For each pixel:
		
		GetPixel (x, y, pixel[0], pixel[1], pixel[2]); //Get pixel colour.
	   average = ((pixel [0] + pixel[1] + pixel[2]) / 3);
		pixel[0] = average;
		pixel[1] = average;
		pixel[2] = average;
		SetPixel (x, y, pixel[0], pixel[1], pixel[2]);
		//Done getting greyscale
	}

}

SDL_Flip(screen);
}



//////////////
//Current projects:


void Experiment2()
{
RenderInterval = 10;
Uint8 MinDifference = 9;
Uint8 T = 255; //Set true and false colour.
Uint8 F = 0;
Uint step = 2; //Set block dimension.
Uint NoOfPixels = pow (step,2); //Number of pixels in block.
Uint8 PixelBlock [NoOfPixels] [3]; //Init pixel block.

//Main loop:
//For each x coord:
for (int  x = 0, RenderPoint = 0; x < SCREEN_WIDTH; x+= step, RenderPoint ++)
{SDL_LockSurface (screen);
	//For each y coord:
	for (int y= 0, satisfied = 0; y < SCREEN_HEIGHT;  y += step)
	{
	//For each block:

   //Fill pixel array, again :P

	for (Uint pixel = 0, x_offset = 0, y_offset = 0; pixel < NoOfPixels; pixel++)
	
		{
		//For each pixel:

		//Retrieve pixel.
		GetPixel (int(x + x_offset), int(y + y_offset), PixelBlock [pixel] [0], PixelBlock [pixel] [1], PixelBlock [pixel] [2]);
		
		MoveCoord (x_offset, y_offset, step, step);
		}
	//Pixel array is full.
	
	//Check whether the pixel block contains a line.
	
	for (int MainPixel = 0; MainPixel < NoOfPixels; MainPixel ++)
	
	{
		for (int ComparingAgainst = MainPixel + 1; ComparingAgainst < NoOfPixels; ComparingAgainst ++)
		{
		if ((ColourDifference (PixelBlock [MainPixel][0], PixelBlock [ComparingAgainst][0]) > MinDifference) || (ColourDifference (PixelBlock [MainPixel][1], PixelBlock [ComparingAgainst][1]) > MinDifference) || (ColourDifference (PixelBlock [MainPixel][2], PixelBlock [ComparingAgainst][2]) > MinDifference))
		satisfied ++;
	
		
		}
	}
		
	if (satisfied > step) SetPixel (NewX, NewY, T,T,T);
	else SetPixel (NewX, NewY, F,F,F);
	satisfied = 0;
	MoveCoord (NewX,NewY, SCREEN_WIDTH/step, SCREEN_HEIGHT/step);

} //end of y

if (RenderPoint == RenderInterval)
{
SDL_UnlockSurface (screen);
	SDL_Flip(screen);
	RenderPoint = 0;
}

}//end of x
SDL_UnlockSurface(screen);
}

void ClearColour (Uint8 r, Uint8 g, Uint8 b, int x = 0, int y = 0, int end_x = SCREEN_WIDTH, int end_y = SCREEN_HEIGHT)
{
SDL_LockSurface (screen);
for (int offset_x = x; offset_x < end_x; offset_x ++)
{
for (int offset_y = y; offset_y < end_y; offset_y ++)
{
SetPixel (offset_x, offset_y, r,g,b);
}
}
SDL_UnlockSurface (screen);
SDL_Flip (screen);
}


#endif