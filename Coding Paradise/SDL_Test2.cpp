#include "SDL/SDL.h"
#include <string>
#include <math.h>


//Screen attributes.
#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1200
unsigned const SCREEN_BPP = 24;



typedef unsigned int Uint;

//Surfaces to be used.
SDL_Surface *image = NULL;
SDL_Surface *screen = NULL;

//Image loading function.
SDL_Surface *load_image (std::string filename)
{
SDL_Surface* workingImage = NULL;
SDL_Surface* optimisedImage = NULL;

workingImage = SDL_LoadBMP (filename.c_str());

if (workingImage != NULL)
optimisedImage = SDL_DisplayFormat (workingImage);	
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

void start () {SDL_Init (SDL_INIT_VIDEO);}

void SetPixel (int& x, int& y, Uint8& r, Uint8& g, Uint8& b, SDL_Surface * surface = screen, bool UseSDLColour = false, Uint SDLColour = 0)
{
	//Choose colour type
	Uint color;
	if (!UseSDLColour) color =  FromRGB (r, g, b, surface);
	else color = SDLColour;
	//
	
    Uint8 * pixel = (Uint8*)surface->pixels;
    pixel += (y * surface->pitch) + (x * sizeof(Uint8) * 3);
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    pixel[0] = (color >> 24) & 0xFF;
    pixel[1] = (color >> 16) & 0xFF;
    pixel[2] = (color >> 8) & 0xFF;
#else
    pixel[0] = color & 0xFF;
    pixel[1] = (color >> 8) & 0xFF;
    pixel[2] = (color >> 16) & 0xFF;
#endif
}


/*
 * Return the pixel value at (x, y) in SDL format
 * NOTE: The surface must be locked before calling this!
 */
Uint GetPixel (int x, int y, SDL_Surface *surface = screen)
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
void GetPixel (int x, int y, unsigned char& r, unsigned char& g, unsigned char& b, SDL_Surface *surface = screen)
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

unsigned char ColourDifference (unsigned char a, unsigned char b)

{
	int container = Uint8(a) - Uint8(b);
	if (container < 0) container *= -1;
	
	return Uint8 (container);
}



int main (int argc, char* argv[])

{
	
//Initialise.
start ();


image = load_image ("TowersTest.bmp");
apply_surface (image, screen);
//////////////////////////////////////////////////////////
SDL_LockSurface(screen);

//Get greyscale

unsigned char pixel[3]; //colour in RGB.
unsigned char average;
int RenderInterval = 100; //refreshes every m horizontal pixels

//scroll through x and y
for (int x = 0, RenderPoint = 0; x < 7264; x ++, RenderPoint++)
{
	
	for (int y = 0; y < 5440; y ++)
	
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
	
if (RenderPoint == RenderInterval)

{
RenderPoint = 0;
if (SDL_Flip(screen) == -1) return 1;
}

}

RenderInterval = 5;

//Generate lining experiment 1:

short step = 3; //pixels x^2
short NoOfPixels = pow (step, 2);
Uint8 PixelBlock [NoOfPixels][3]; //second for colour
Uint SizeOfBlock;
Uint MinDifference = 1;

Uint8 TrueColour[] = {255,255,255};
Uint8 FalseColour[] = {0,0,0};

bool found = false;

int NewX = 0, NewY = 0; //New processed file coordintes.

//scroll through x and y by 4 pixels:
for (int y = 0, RenderPoint = 0; y < 5440; y += step, RenderPoint++)
{
	
	for (int x = 0; x < 7264; x +=step)
	
	{
		//For each pixel block:
		
		//Fill pixel array
		for (int x_offset = 0; x_offset < step; x_offset ++)
			{
					for (int y_offset = 0, iteration = 0; y_offset < step; y_offset ++)
			{
			GetPixel (x + x_offset, y + y_offset, PixelBlock[iteration] [0], PixelBlock [iteration] [1], PixelBlock [iteration] [2]);
			}
			}
			//Pixel array should be filled.
			
		

	
	
			SizeOfBlock = sizeof (PixelBlock) / sizeof (Uint);
			
//	not found by default: 
	SetPixel (NewX, NewY, FalseColour[0], FalseColour[1], FalseColour[2]);
		
		for (int i = 0; i < SizeOfBlock; i ++)
	{//comparing against..
			for (int location = i; location < SizeOfBlock; location ++)
		
			{//If difference between two pixels exists:
				if (ColourDifference (PixelBlock[i][0], PixelBlock[location][0]) > MinDifference) {found = true; break;}
			} if (found == true) {break; SetPixel (NewX, NewY, TrueColour[0], TrueColour[1], TrueColour[2]);}
			//move coordinates

	}
	
	
	
			
				if (NewX < (SCREEN_WIDTH / step)) NewX++;
			else {NewX = 0; NewY ++;}
			
			
if (RenderPoint == RenderInterval)

{
RenderPoint = 0;
if (SDL_Flip(screen) == -1) return 1;
}

	}//end of x
}

//End of experiment 1.

SDL_UnlockSurface(screen);
//////////////////////////////////////////////////////////




SDL_Delay (10000);

SDL_FreeSurface (image);

SDL_Quit();

return 0;
	
}