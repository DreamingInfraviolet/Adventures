#include "texture.h"

using namespace std;


	Texture::Texture ()
	{
		rect.x=0;
		rect.y=0;
	}
	
	Texture::Texture (const char path []) : Texture()
	{
		fromBMP (path);
	}
	
	
Texture::~Texture ()
{
	if (texture != NULL)
	SDL_DestroyTexture (texture);
}

void Texture::clear ()
{
	SDL_DestroyTexture (texture);
	rect.w=0;
	rect.h=0;
}

void Texture::draw(bool ignoreRect)
{
	extern SDL_Renderer* gRenderer;
	if (ignoreRect)
		SDL_RenderCopy (gRenderer, texture, NULL, NULL);
	else
		SDL_RenderCopy (gRenderer, texture, NULL, &rect);
}

bool Texture::fromText (const string& text, SDL_Color color)
{
	extern SDL_Renderer* gRenderer;
	extern TTF_Font* gFont;
	
	SDL_Surface* surface = TTF_RenderText_Blended (gFont, text.c_str(),  color); //problem
	if( surface == NULL )
    {
        cout <<  "Unable to render text surface! SDL_ttf Error: " << TTF_GetError();
        return false;
    }

    SDL_Texture* texture_ = SDL_CreateTextureFromSurface (gRenderer, surface);
   
    if (texture_ == NULL)
    {
    	cout <<	"Could not create texture from surface for text!\n";
    	 SDL_FreeSurface (surface);
    	return false;
    }
    
    clear ();

    texture=texture_;
    
    rect.w=surface->w;
    rect.h=surface->h;
    
     SDL_FreeSurface (surface);

    return true;
}


bool Texture::fromBMP (const char path[], SDL_Color* colorKey)
{
	extern SDL_Renderer* gRenderer;
	
	SDL_Surface *loadedSurface = SDL_LoadBMP(path);
	if (loadedSurface == NULL)
	{
		cout << "Could not load " << path << "\n";
		return false;
	}
	
 //Color key image
       if (colorKey != NULL)  SDL_SetColorKey( loadedSurface, SDL_TRUE, SDL_MapRGB( loadedSurface->format, colorKey->r, colorKey->g, colorKey->g) );
	SDL_Texture *texture_ =
		SDL_CreateTextureFromSurface(gRenderer, loadedSurface);
		
	if (texture_ == NULL)
	{
		cout << "Could not create texture from " << path << "!\n";
		SDL_FreeSurface (loadedSurface);
		return false;
	}

	clear();
	texture = texture_;
	rect.w=loadedSurface->w;
	rect.h=loadedSurface->h;
	
	SDL_FreeSurface (loadedSurface);
	
	return true;
}