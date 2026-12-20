void drawSquare(int y, int x, Uint8 r = 255, Uint8 g = 255, Uint8 b =
				255, bool border = false)
{
	const int size = 75;		// size for 600/600 screen

	x *= size;
	y *= size;

	for (int i = x; i < size + x; i++)
		for (int j = y; j < size + y; j++)
		{
			SetPixel(i, j, r, g, b);

		}

	if (border)
	{
		for (int i = x; i < x + size; i++)
		{
			SetPixel(i, y, Uint8(255), Uint8(0), Uint8(0));
			SetPixel(i, y + size - 1, Uint8(255), Uint8(0), Uint8(0));
		}
		for (int i = y; i < y + size; i++)
		{
			SetPixel(x, i, Uint8(255), Uint8(0), Uint8(0));
			SetPixel(x + size - 1, i, Uint8(255), Uint8(0),
					 Uint8(0));
		}

	}


}



/*

enum Figures
{ empty = 0, king_w = 1, queen_w = 2, rook_w = 3, bishop_w = 4, knight_w =
		5, pawn_w = 6, king_b = 7, queen_b = 8,
	rook_b = 9, bishop_b = 10, knight_b = 11, pawn_b = 12
};
*/

vector < pair < int, int > >getMoves(vector <Figures>& white, vector<Figures>& black, int index, bool side) //true = white
{
static Figure board [8][8];

for (int i = 0; i < 8; i++)
for (int j = 0; j < 8; j++)
board[i][j] = empty;



for (int i = 0; i < white.size(); i++)
board[(white[i].x)][(white[i].y)] = white[i].figure;
for (int i = 0; i < black.size(); i++)
board[(black[i].x)][(black[i].y)] = black[i].figure;


int x, y;
Figure figure;
if (side)
{
x = white[index].x;
y = white[index].y;
figure = white[index].figure;
}

else
{
x =black[index].x;
y = black[index].y;
figure = black[index].figure;
}


	vector < pair < int, int > >moves(0);


	switch (figure)
	{

	case pawn_w:
		{
			if (y == 6)
				if (board [x][4] == empty) moves.push_back(pair < int, int >(x, 4));

			if (y > 0)
			{
				if (board[x][y - 1] == empty)
					moves.push_back(pair < int, int >(x, y - 1));



				if (board[x - 1][y - 1] != empty && x > 0)
				{
					moves.push_back(pair < int, int >(x - 1, y - 1));
				}

				if (board[x + 1][y - 1] != empty && x < 7)
				{
					moves.push_back(pair < int, int >(x + 1, y - 1));
				}
			}
			break;
		}



	case pawn_b:
		{
			if (y == 1)
				if (board[x][3] == empty) moves.push_back(pair < int, int >(x, 3));

			if (y < 7)
			{
				if (board[x][y + 1] == empty)
					moves.push_back(pair < int, int >(x, y + 1));



				if (board[x - 1][y + 1] != empty && x > 0)
				{
					moves.push_back(pair < int, int >(x - 1, y + 1));
				}

				if (board[x + 1][y + 1] != empty && x < 7)
				{
					moves.push_back(pair < int, int >(x + 1, y + 1));
				}
			}
			break;
		}






	case bishop_w:
	case bishop_b:
		{
			for (int i = x + 1, j = y + 1; i < 8 && j < 8; i++, j++)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			for (int i = x - 1, j = y + 1; i > -1 && j < 8; i--, j++)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			for (int i = x + 1, j = y - 1; i < 8 && j > -1; i++, j--)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			for (int i = x - 1, j = y - 1; i > -1 && j > -1; i--, j--)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			break;
		}




	case rook_w:
	case rook_b:
		{
			// plan:
			// Add all possible movements in range.
			// if obstacle, add and then break

			if (x > 0)
				for (int i = x - 1; i > -1; i--)
				{
					moves.push_back(pair < int, int >(i, y));
					if (board[i][y] != empty)
					{
						break;
					}
				}

			if (x < 7)
				for (int i = x + 1; i < 8; i++)
				{
					moves.push_back(pair < int, int >(i, y));
					if (board[i][y] != empty)
					{
						break;
					}
				}

			if (y > 0)
				for (int i = y - 1; i > -1; i--)
				{
					moves.push_back(pair < int, int >(x, i));
					if (board[x][i] != empty)
					{
						break;
					}
				}

			if (y < 7)
				for (int i = y + 1; i < 8; i++)
				{
					moves.push_back(pair < int, int >(x, i));

					if (board[x][i] != empty)
					{
						break;
					}
				}

			break;
		}


	case knight_w:
	case knight_b:
		{

			// +3,-1.+1,-3

			if (x > 0)
			{
				if (y > 1)
					moves.push_back(pair < int, int >(x - 1, y - 2));
				if (y < 6)
					moves.push_back(pair < int, int >(x - 1, y + 2));
			}

			if (x > 1)
			{
				if (y > 0)
					moves.push_back(pair < int, int >(x - 2, y - 1));
				if (y < 7)
					moves.push_back(pair < int, int >(x - 2, y + 1));
			}


			if (x < 7)
			{
				if (y > 1)
					moves.push_back(pair < int, int >(x + 1, y - 2));
				if (y < 6)
					moves.push_back(pair < int, int >(x + 1, y + 2));
			}

			if (x < 6)
			{
				if (y > 0)
					moves.push_back(pair < int, int >(x + 2, y - 1));
				if (y < 7)
					moves.push_back(pair < int, int >(x + 2, y + 1));
			}


			break;
		}



	case king_w:
	case king_b:
		{
			for (int i = (x > 0) ? x - 1 : x; i < x + 2; i++)
			{
				if (i == 8)
					break;

				for (int j = (y > 0) ? y - 1 : y; j < y + 2; j++)
				{
					if (j == 8)
						break;

					if (i == x && j == y)
						continue;

					moves.push_back(pair < int, int >(i, j));

				}
			}

			break;
		}

	case queen_w:
	case queen_b:
		{
			// plan:
			// Add all possible movements in range.
			// if obstacle, add and then break
			if (x > 0)
				for (int i = x - 1; i > -1; i--)
				{
					moves.push_back(pair < int, int >(i, y));
					if (board[i][y] != empty)
					{
						break;
					}
				}

			if (x < 7)
				for (int i = x + 1; i < 8; i++)
				{
					moves.push_back(pair < int, int >(i, y));
					if (board[i][y] != empty)
					{
						break;
					}
				}

			if (y > 0)
				for (int i = y - 1; i > -1; i--)
				{
					moves.push_back(pair < int, int >(x, i));
					if (board[x][i] != empty)
					{
						break;
					}
				}

			if (y < 7)
				for (int i = y + 1; i < 8; i++)
				{
					moves.push_back(pair < int, int >(x, i));

					if (board[x][i] != empty)
					{
						break;
					}
				}

			for (int i = x + 1, j = y + 1; i < 8 && j < 8; i++, j++)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			for (int i = x - 1, j = y + 1; i > -1 && j < 8; i--, j++)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			for (int i = x + 1, j = y - 1; i < 8 && j > -1; i++, j--)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			for (int i = x - 1, j = y - 1; i > -1 && j > -1; i--, j--)
			{
				moves.push_back(pair < int, int >(i, j));
				if (board[i][j] != empty)
				{
					break;
				}
			}

			break;
		}








	}



	// check which enemies it can kill :3
	for (int i = 0; i < moves.size(); i++)
	{
		if (board[moves[i].first][moves[i].second] == empty)
		{
			continue;
		}

		if ((figure > pawn_w
			 && board[moves[i].first][moves[i].second] > pawn_w)
			|| (figure < king_b
				&& board[moves[i].first][moves[i].second] < king_b))
		{
			moves.erase(moves.begin() + i, moves.begin() + i + 1);
			// if (i!=0) not needed since the next i will be i++
			i--;
		}

	}

	return moves;

}