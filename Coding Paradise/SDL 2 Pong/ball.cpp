#include "ball.h"
int Random (int,int);

SDL_Texture* LoadTexture (const char path [], SDL_Renderer* renderer);

Ball::Ball (int x_, int y_, const char spritePath [], SDL_Renderer* renderer)
{
	SDL_Color ignoreColor;
	ignoreColor.r=0;
	ignoreColor.g=0;
	ignoreColor.b=0;
	ignoreColor.a=255;
	
	texture.fromBMP (spritePath, &ignoreColor);
	texture.rect.x=x_;
	texture.rect.y=y_;
	texture.rect.w=size;
	texture.rect.h=size;
	
	sound = NULL;
	
	sound = Mix_LoadWAV ("touch.wav");
	if (sound == NULL) std::cout << "Could not load touch.wav! " <<Mix_GetError()<<"\n";
}

Ball::~Ball ()
{
	Mix_FreeChunk (sound);
}

void Ball::setForce (double x_, double y_)
{
	force.x=x_;
	force.y=y_;
}

void Ball::draw ()
{
	
	texture.draw();

}

bool Ball::advance (double deltaTime, Bar* bar1, Bar* bar2, int& points1, int& points2)
{
static double halfSize = size/2.0;

//if one side won:
if (texture.rect.x + halfSize < 0)
{
points2++;
texture.rect.x = screenW/2;
texture.rect.y = screenH/2;
return true;
}
if (texture.rect.x-texture.rect.h - halfSize > screenW)
{
points1++;
texture.rect.x = screenW/2;
texture.rect.y = screenH/2;
return true;
}

if (texture.rect.y - halfSize > screenH)
{
texture.rect.y = 0-halfSize;
}
if (texture.rect.y + halfSize < 0)
{
texture.rect.y = screenH+halfSize;
}

if (bar1->checkIntersection (&texture.rect))
{
if (force.x<0)
{force.x*=-1;
force.y+=bar1->speed*frictionMultiplier+Random (-maxSpeedH/5.0, maxSpeedH/5.0);
Mix_PlayChannel (-1, sound, 0);
}
}
if (bar2->checkIntersection (&texture.rect))
{
if (force.x>0)
{
force.x*=-1;
force.y+=bar2->speed*frictionMultiplier+Random (-maxSpeedH/5.0,maxSpeedH/5.0);
Mix_PlayChannel (-1,sound,0);
}
}

if (force.y > maxSpeed) force.y = maxSpeedH;
else if (force.y < -maxSpeed )force.y = -maxSpeedH;

texture.rect.x+=force.x*deltaTime;
texture.rect.y+=force.y*deltaTime;

return false;


}