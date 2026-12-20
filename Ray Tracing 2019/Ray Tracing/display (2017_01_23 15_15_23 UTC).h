#pragma once
#include <mutex>
#include <sstream>
#include <thread>

#include "render.h"

std::string toString(long number)
{
	std::ostringstream stream;
	stream << number;
	return std::string(stream.str());
}

//Screen dimensions must be multiples of 5. Trivial optimisations - trivial requirment.
class Display
{
private:
SDL_Window* screen;
SDL_Texture* screenTexture;
SDL_Renderer* sdlrenderer;
std::mutex screenPixelsMx;
Pixel* renderedImagePointer;
#ifndef WIN32
TTF_Font* mainFont;
#endif
unsigned screenw, screenh;

Renderer renderer;
public:

Display()
{
	renderedImagePointer = nullptr;
	screen=nullptr;
	screenTexture=nullptr;
#ifndef WIN32
	mainFont=nullptr;
#endif
}

unsigned getWidth() {return screenw;}
unsigned getHeight() {return screenh;}

bool initialise(Descriptors* desc)
{
	if (!renderer.initialise(desc, this))
		return false;

	screenw = desc->displayDesc.screenw;
	screenh = desc->displayDesc.screenh;

	if (screenw % desc->renderDesc.renderBlockSize != 0 || screenh % desc->renderDesc.renderBlockSize != 0) return false;

	SDL_SetHint (SDL_HINT_RENDER_SCALE_QUALITY, "nearest");

	screen = SDL_CreateWindow ("Software Renderer", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, screenw, screenh, 
#ifndef WIN32
		SDL_WINDOW_FULLSCREEN_DESKTOP |
#endif
		SDL_WINDOW_OPENGL);
	if (!screen) return false;
	
	sdlrenderer = SDL_CreateRenderer(screen, -1, 0);
	if (!sdlrenderer) return false;
	
	screenTexture = SDL_CreateTexture(sdlrenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, screenw, screenh);
	if (!screenTexture) return false;
	
	SDL_RenderSetLogicalSize(sdlrenderer, screenw, screenh);
	SDL_SetRenderDrawColor(sdlrenderer, 0, 0, 255, 255);
	SDL_RenderClear(sdlrenderer);

	
#ifndef WIN32
	if (TTF_Init() == -1) return false;
	mainFont = TTF_OpenFont ("Capsmall.ttf", 30);
	if (!mainFont) 
	{
        std::cout <<  "Unable to load main font. SDL_ttf Error: " << TTF_GetError();
        return false;
    }
#endif
	
	
	return true;
}

void shutdown()
{
	if (sdlrenderer) SDL_DestroyRenderer (sdlrenderer);
	if (screenTexture) SDL_DestroyTexture(screenTexture);
	if (screen) SDL_DestroyWindow(screen);
	renderer.shutdown();
#ifndef WIN32
	if (mainFont) TTF_CloseFont(mainFont);
	TTF_Quit();
#endif
	SDL_Quit();
}

#ifdef WIN32
void drawText(const std::string& text, unsigned x, unsigned y)
{
	std::cout << text << "\n";
}
#elif
void drawText(const std::string& text, unsigned x, unsigned y)
{
	SDL_Color color; color.r = 0; color.g = 200; color.b = 0; color.a = 255;
	SDL_Surface* surface = nullptr;
	surface = TTF_RenderText_Blended(mainFont, text.c_str(), color);
	if (!surface)
	{
		std::cout << "Unable to render text surface! SDL_ttf Error: " << TTF_GetError();
		return;
	}

	SDL_Texture* texture = nullptr;
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture) return;
	SDL_Rect rect;
	rect.x = x;
	rect.y = y;
	rect.h = surface->h;
	rect.w = surface->w;
	SDL_RenderCopy(renderer, texture, NULL, &rect);
}
#endif

void finalisePixelDraw()
{
	SDL_UpdateTexture(screenTexture, NULL, renderedImagePointer, screenw*sizeof(Pixel));
	SDL_RenderCopy(sdlrenderer, screenTexture, NULL, NULL);
}

void flip()
{
	SDL_RenderPresent(sdlrenderer);
}


void frame()
{
	renderedImagePointer = renderer.frame();
}
};