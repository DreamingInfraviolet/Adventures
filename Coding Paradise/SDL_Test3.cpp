#include <string>
#include "SDL2/SDL.h"
#include <math.h>
#include <fstream>
using namespace std;
//ofstream Log;
 
#include "VectorDrak.h"
#include "DrakSDL.h"
#include "MathDrak.h"
#include "Renderer.h"


 
const char name [] = "Current.bmp";



int main (int argc, char* argv[])

{
	
//Initialise. 
start (); 

SDL_Renderer *renderer;

SDL_Window *window;
SDL_CreateWindowAndRenderer(0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP, &window, &renderer);

SDL_Texture * screen= SDL_CreateTexture(renderer,
                               SDL_PIXELFORMAT_RGBA8888,
                               SDL_TEXTUREACCESS_STREAMING,
                               640, 480);





SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");  // make the scaled rendering look smoother.
SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);

Log.open ("log.txt"); if (!Log.is_open()) return 3;
Log << "beginning";

if (screen == NULL) return 1;

image = load_image ("marbles.bmp");
//apply_surface (image, screen);
////////////////////////////////////////////////////////
Uint8 a[3] = {255,255,255};

ClearColour (Uint8(0), Uint8(0), Uint8(255));
triangle2D tri (55,50,550,50,300,500);
DrawTriangleWireframe (tri, Uint8(255), Uint8(0), Uint8(0), 10);


line na (55,50,550,50);
//DrawLine (na, a[0] ,a[1],a[2]);
//DrawLine (550, 50,300,500, a[0],a[1],a[2]);
//DrawLine (300,500,55,50, a[0],a[1],a[2]);

DrawLine (50,50,700,600, (Uint8)0, Uint8(255), Uint8(0), 4);


SDL_UpdateTexture(screen, NULL, a, 640 * sizeof (Uint32));
SDL_RenderClear(renderer);
SDL_RenderCopy(renderer, screen, NULL, NULL);
SDL_RenderPresent(renderer);

//////////////////////////////////////////////////////////

//SDL_SaveBMP(screen, name);

//Finish up :3 
SDL_Delay (50000);
SDL_FreeSurface (image);
Log.close(); 
SDL_Quit();
return 0;

}