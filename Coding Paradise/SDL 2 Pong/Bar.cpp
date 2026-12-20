#include "bar.h"

Bar::Bar (int screenx, int screeny, bool team)
	{
		screenWidth = screenx;
		screenHeight = screeny;
		reset();
		texture.rect.x = team ? 60 : screenWidth-60;
texture.fromBMP("bar.bmp");
texture.rect.w = 30;
texture.rect.h = 80;
	}
	
	void Bar::reset ()
	{
		extern int screenH;
		speed = 0;
		texture.rect.y = screenH/2;
	}

void Bar::setPos (int height)
{
	int halfHeight = texture.rect.h/2;
	if (height < halfHeight)
		height = halfHeight;
		
	else if (height > screenHeight-halfHeight)
		height = screenHeight-halfHeight;

speed = texture.rect.y;
		
   texture.rect.y = height - halfHeight;

speed = texture.rect.y-speed;
}

	void Bar::draw ()
	{
		extern SDL_Renderer* gRenderer;
        texture.draw();
	}

bool Bar::checkIntersection (SDL_Rect* recti)
{
return (((recti->x >= texture.rect.x && recti->x <= texture.rect.x+texture.rect.w)
    || (recti->x+recti->w >= texture.rect.x && recti->x+recti->w <= texture.rect.x+texture.rect.w))
&&
((recti->y >= texture.rect.y && recti->y <= texture.rect.y+texture.rect.h)
    || (recti->y+recti->h >= texture.rect.y && recti->y+recti->h <= texture.rect.y+texture.rect.h)));

}