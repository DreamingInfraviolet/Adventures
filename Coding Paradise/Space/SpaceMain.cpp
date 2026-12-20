#include <iostream>
#include <string>
#include <fstream>
#include "SDL2/SDL.h"

const int s_width = 800, s_height = 600;
using namespace std;

ofstream Log ("log.txt");

int main ()
{
Log << "Heh";
Log.close();



//Initialise SDL :)
if (SDL_Init (SDL_INIT_EVERYTHING == -1))
{Log << "Could not initialise! - " << SDL_GetError(); Log.close(); return 1;}

SDL_Window* window = nullptr;
window = SDL_CreateWindow ("Space", 0, 0, s_width, s_height, SDL_WINDOW_SHOWN);
if (window == nullptr)
{Log<<"Could not create the window :/\n" << SDL_GetError(); Log.close(); return 2;}

SDL_Renderer* renderer = nullptr;
renderer = SDL_CreateRenderer (window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
if (renderer== nullptr)
{Log<<"Could not create the renderer :/\n" << SDL_GetError(); Log.close(); return 3;}

//Finished setting up SDL :3




//Load image ^_^
SDL_Surface* bmp = nullptr;
bmp = SDL_LoadBMP ("hello.bmp");
if (bmp == nullptr)
{Log<<"Could not load the BMP :/\n" << SDL_GetError(); Log.close(); return 4;}

//Convert to a texture for performance.
SDL_Texture* tex = nullptr;
tex = SDL_CreateTextureFromSurface (renderer, bmp);
if (tex == nullptr)
{Log<<"Could make the texture :/\n" << SDL_GetError(); Log.close(); return 5;}

//Free surface :3
SDL_FreeSurface (bmp);

SDL_RenderClear (renderer); //Clear the screen :3
SDL_RenderCopy (renderer, tex, NULL, NULL);
SDL_RenderPresent (renderer);

SDL_Delay (10000);

SDL_DestroyTexture (tex);
SDL_DestroyRenderer (renderer);
SDL_DestroyWindow (window);

Log << ":3";
Log.close();
SDL_Quit();
return 0;
}