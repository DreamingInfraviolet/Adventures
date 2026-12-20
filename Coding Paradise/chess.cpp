#include "SDL.h"
#include <string>
#include <math.h>
#include <fstream>
#include <vector>
#include <time.h>
#include <thread>
#include "DrakSDL.h"
using namespace std;
// ofstream Log;


enum Figure
{ king_w = 0, queen_w = 1, rook_w = 2, bishop_w = 3, knight_w = 4, pawn_w =
		5, king_b = 6, queen_b = 7,
	rook_b = 8, bishop_b = 9, knight_b = 10, pawn_b = 11
, empty = 12};



class FigureImages
{
public:
	SDL_Surface *figures[12];

	  FigureImages()
	{
		figures[0] = load_image("chess/king_w.bmp");
		figures[1] = load_image("chess/queen_w.bmp");
		figures[2] = load_image("chess/rook_w.bmp");
		figures[3] = load_image("chess/bishop_w.bmp");
		figures[4] = load_image("chess/knight_w.bmp");
		figures[5] = load_image("chess/pawn_w.bmp");

		figures[6] = load_image("chess/king_b.bmp");
		figures[7] = load_image("chess/queen_b.bmp");
		figures[8] = load_image("chess/rook_b.bmp");
		figures[9] = load_image("chess/bishop_b.bmp");
		figures[10] = load_image("chess/knight_b.bmp");
		figures[11] = load_image("chess/pawn_b.bmp");
	}

	 ~FigureImages()
	{
		for (int i = 0; i < 12; i++)
			SDL_FreeSurface(figures[i]);
	}

	void render(int x, int y, Figure figure)
	{
		drawFigure(x, y, figures[figure]);
	}
};



class Figures
{
  public:

	int x, y;
bool dead;
	Figure figure;

	// constructor
	  Figures(Figure figureParam, int locX, int locY)
	{
		x = locX;
		y = locY;
dead = false;
		figure = figureParam;
	}

	void move(int newX, int newY)
	{
		x = newX;
		y = newY;

		// pawn/queen relationship :3

		if (figure == pawn_w && y == 0)
			figure = queen_w;

		if (figure == pawn_b && y == 7)
			figure = queen_b;
		// 

	}

};


#include "chess.h"
#include "chessAI.h"
// Screen attributes.
// #define SCREEN_WIDTH 600
// #define SCREEN_HEIGHT 600


typedef unsigned int Uint;


int main(int argc, char *argv[])
{
	// Initialise.
	SDL_Init(SDL_INIT_VIDEO);

	Log.open("log.txt", std::ofstream::app);
	Log << "\n\n";
	screen =
		SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP,
						 SDL_SWSURFACE);
	if (screen == NULL)
		return 2;

	SDL_Event event;
	// ///////////////////////////////////////////////////////

	// initialise pieces
FigureImages figureImages;

	vector < Figures > figures_w;
	vector < Figures > figures_b;
	for (int x = 0; x < 8; x++)
	{
		figures_w.push_back(Figures(pawn_w, x, 6));
		figures_b.push_back(Figures(pawn_b, x, 1));
		if (x == 0 || x == 7)
		{
			figures_w.push_back(Figures(rook_w, x, 7));
			figures_b.push_back(Figures(rook_b, x, 0));
		}
		else if (x == 2 || x == 5)
		{
			figures_w.push_back(Figures(bishop_w, x, 7));
			figures_b.push_back(Figures(bishop_b, x, 0));
		}
		else if (x == 1 || x == 6)
		{
			figures_w.push_back(Figures(knight_w, x, 7));
			figures_b.push_back(Figures(knight_b, x, 0));
		}
		else if (x == 3)
		{
			figures_w.push_back(Figures(queen_w, x, 7));
			figures_b.push_back(Figures(king_b, x, 0));
		}
		else if (x == 4)
		{
			figures_w.push_back(Figures(king_w, x, 7));
			figures_b.push_back(Figures(queen_b, x, 0));
		}
	}
	// 
	int cursorPos[2] = { 4, 7 };
	bool selected = false;
	vector < pair < int, int > >possibleMoves;
int index = 0;

	while (true)				// main game loop
	{


		SDL_LockSurface(screen);
		SDL_FillRect(screen, NULL, 0x000000);


		if (SDL_PollEvent(&event))
		{
			if (event.type == SDL_KEYDOWN)
			{
				switch (event.key.keysym.sym)
				{
				case SDLK_RIGHT:
					if (cursorPos[0] < 7)
						cursorPos[0]++;
					else
						cursorPos[0] = 0;
					break;
				case SDLK_LEFT:
					if (cursorPos[0] > 0)
						cursorPos[0]--;
					else
						cursorPos[0] = 7;
					break;
				case SDLK_DOWN:
					if (cursorPos[1] < 7)
						cursorPos[1]++;
					else
						cursorPos[1] = 0;
					break;
				case SDLK_UP:
					if (cursorPos[1] > 0)
						cursorPos[1]--;
					else
						cursorPos[1] = 7;
					break;
				case SDLK_RETURN:


					bool movable = false;
					for (int i = 0; i < possibleMoves.size(); i++)
					{
						if (possibleMoves[i].first == cursorPos[0] &&
							possibleMoves[i].second == cursorPos[1])
						{
							movable = true;
							break;
						}
					}

					if (selected && movable)
					{			// move piece

						figures_w[index].move (cursorPos[0], cursorPos[1]);

//check whether killed somebody
for (int i = 0; i < figures_b.size(); i++)
if (figures_b[i].x == figures_w[index].x && figures_b[i].y == figures_w[index].y)
{
figures_b.erase (figures_b.begin()+i, figures_b.begin()+i+1);
break;
}

						selected = false;

						// ai:
		vector < int > aiDecision = aiChooseMove(figures_w, figures_b);

if (aiDecision[0] == -1) return 1; //check for errors

figures_b[aiDecision[0]].move (aiDecision[1], aiDecision[2]);

//check whether killed somebody
for (int i = 0; i < figures_w.size(); i++)
if (figures_w[i].x == aiDecision[1] && figures_w[i].y == aiDecision[2])
{
figures_w.erase (figures_w.begin()+i, figures_w.begin()+i+1);
break;
}


					}

else if (selected) selected = false;

					else if (!selected)
					{
	
						// determine whether white pieces are in
						// cursor
						for (int i = 0; i < figures_w.size(); i++)
							if (figures_w[i].x == cursorPos[0]
								&& figures_w[i].y == cursorPos[1])
							{
selected = true;
index = i;
possibleMoves = getMoves (figures_w, figures_b, i, true);
	break;
							}

				}
break;
				}

			}
		}


				// draw board :3

	bool blackOrWhite = true;
				for (int i = 0; i < 8; i++)
				{

					for (int j = 0; j < 8; j++)
					{
						if (blackOrWhite)
							drawSquare(i, j, Uint8(255), Uint8(255),
									   Uint8(255));
						else
							drawSquare(i, j, Uint8(30), Uint8(0), Uint8(0));
						blackOrWhite = !blackOrWhite;
					}

					blackOrWhite = !blackOrWhite;
				}
				// 




				unsigned int ticks = SDL_GetTicks() / 70;

				// Draw possible moves :3
				if (selected)
				{
					for (int i = 0; i < possibleMoves.size(); i++)
						drawSquare(possibleMoves[i].first,
								   possibleMoves[i].second, Uint8(255), Uint8(200), Uint8(10), true);
				}

				if (ticks % 10 < 5)
				{
					if (selected)
						drawSquare(figures_w[index].x, figures_w[index].y, Uint8(160), Uint8(0), Uint8(0));


					drawSquare(cursorPos[0], cursorPos[1], Uint8(255),
							   Uint8(0), Uint8(0));
				}



				// draw figures :3
				SDL_UnlockSurface(screen);
for (int i = 0; i < figures_w.size(); i++) figureImages.render (figures_w[i].x, figures_w[i].y, figures_w[i].figure);
for (int i = 0; i < figures_b.size(); i++) figureImages.render (figures_b[i].x, figures_b[i].y, figures_b[i].figure);
				// 



				SDL_Flip(screen);

			}

 ////////////////////////////////////////////////////////
			SDL_Delay(50000);
			SDL_Quit();
			return 0;
		}