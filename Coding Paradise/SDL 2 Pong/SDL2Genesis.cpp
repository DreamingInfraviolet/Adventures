//about 700 lines 8)

#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>

#include <sstream>
#include <iostream>
#include <time.h>
#include <cstdlib>

#include "texture.h"
#include "bar.h"
#include "ball.h"
#include "randdrak.h"
#include "Vector2d.h"

using namespace std;

TTF_Font* gFont=NULL;
SDL_Renderer* gRenderer=NULL;



int screenH = 0, screenW =0;

	enum GameMode
	{ menu, game, quit, countdownM};
	
	
bool initialise(SDL_Renderer * &renderer, SDL_Window * &window);
void ManageEvents( GameMode& mode, Bar* bar1, Bar* bar2);

string ToString (int num)
{
	ostringstream stream;
	stream << num;
	return stream.str();
}





int main(int argc, char *argv[])
{
	
	SDL_Window *window;

	double speed = 4.0;
	double deltaTime = 3.0;
	const double speedLimit = 10;
	const double speedStep = 0.0004;
	GameMode currentMode = menu;
	
	freopen ("Debug Output.txt", "w", stdout);
	

	if (!initialise(gRenderer, window))
		return 1;

gFont = TTF_OpenFont ("Capsmall.ttf", 95);
if (gFont==NULL) return 1;

	
	Bar bar(1900, 1200, true);
	Bar bar2(1900, 1200, false);
	Texture background ("space.bmp");
	Ball ball(screenW / 2, screenH / 2, "circle_green.bmp", gRenderer);

	SDL_Color textColor;
	textColor.r=240;textColor.g=5;textColor.b=0;textColor.a=255;
	
	SDL_Color countdownTextColor;
	countdownTextColor.r=255;countdownTextColor.g=0;countdownTextColor.b=0;countdownTextColor.a=255;
	
	double countDownTimer = 0;
	Texture countdown [4];
	countdown[0].fromText ("3", countdownTextColor);
	countdown[1].fromText ("2", countdownTextColor);
	countdown[2].fromText ("1", countdownTextColor);
	countdown[3].fromText ("GO!", countdownTextColor);
	for (int i = 0; i < 4; ++i)
	{
		countdown[i].rect.x = (screenW-countdown[i].rect.w)/2;
		countdown[i].rect.y = screenH/2;
	}
	
	int score1Points = 0, score2Points = 0;
	Texture score1, score2;
score1.rect.x=screenW*0.25-score1.rect.w/2;
score2.rect.x=screenW*0.75-score2.rect.w/2;
			score1.fromText (ToString(score1Points), textColor);
			score2.fromText (ToString(score2Points), textColor);


		 SDL_Rect playRect;
		 SDL_Rect quitRect;
		 
		 playRect.x = 20;
		 playRect.y = 20;
		 playRect.h = screenH/2-20;
		 playRect.w = screenW-40;
		 quitRect.x = 20;
		 quitRect.y = screenH/2+20;
		 quitRect.h = screenH/2 -20;
		 quitRect.w = screenW-40;
		 
		 Texture playTexture;
		 playTexture.fromText ("Play", textColor);
		 playTexture.rect.x = screenW/2 - playTexture.rect.w/2;
		 playTexture.rect.y = playRect.y+4;
		 
		  Texture quitTexture;
		 quitTexture.fromText ("Quit", textColor);
		 quitTexture.rect.x = screenW/2 - quitTexture.rect.w/2;
		 quitTexture.rect.y = quitRect.y+4;

//return 0;
		 

	while (currentMode != quit)
	{
		switch (currentMode)
		{
			case game:
		SDL_RenderClear(gRenderer);
		background.draw(true);

		// If someone scored
		if (ball.advance(deltaTime, &bar, &bar2, score1Points, score2Points))
		{
			//Just send to countdown mode :3
			score1.fromText (ToString(score1Points), textColor);
			score2.fromText (ToString(score2Points), textColor);
			score1.rect.x=screenW*0.25-score1.rect.w/2;
			score2.rect.x=screenW*0.75-score2.rect.w/2;
			
			currentMode = countdownM;
			countDownTimer = 0;
			continue;
		}


		ManageEvents(currentMode, &bar, &bar2);
speed+=speedStep;

		ball.draw();
		bar.draw();
		bar2.draw();
		
		score1.draw();
score2.draw();
		 SDL_RenderPresent(gRenderer);
		 
		 break;
		 
		 case countdownM:
		 SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
		SDL_RenderClear(gRenderer);
		background.draw(true);
		static int countdownStep = 80;
		
		if (countDownTimer < countdownStep)
		{
			countdown[0].draw();
		}
		else if (countDownTimer < countdownStep*2)
		{
			countdown[1].draw();
		}
		else if (countDownTimer < countdownStep*3)
		{
			countdown[2].draw();
		}
		else if (countDownTimer < countdownStep*4)
		{
			countdown[3].draw();
		}
		else
		{
			speed+=0.5;
			if (speed >speedLimit) speed = speedLimit;
			ball.setForce(Random(0, 1) ? (int)speed : -(int)speed, 0);
			bar.reset();
			bar2.reset();
			currentMode = game;
			continue;
		}
		
		countDownTimer+=deltaTime;
		
		score1.draw();
		score2.draw();
		 SDL_RenderPresent(gRenderer);
		 
		 break;
		 
		 case menu: 
ManageEvents(currentMode, NULL, NULL);


		 SDL_SetRenderDrawColor (gRenderer, 0,0,0,255);
		 SDL_RenderClear (gRenderer);
		 SDL_SetRenderDrawColor (gRenderer, 255, 255,255,255);
		 SDL_RenderDrawRect (gRenderer, &playRect);
		 SDL_RenderDrawRect (gRenderer, &quitRect);
		 
		 playTexture.draw();
		 quitTexture.draw();
		 SDL_RenderPresent (gRenderer);
	//	 return 1;
		 break;
	}
	
	}

	 delete gRenderer;
	 delete window;

	SDL_DestroyWindow(window);
	Mix_Quit();
	SDL_Quit();

	return 0;
}