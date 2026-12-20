int checkVictory (vector <Figures> figureW, vector <Figures> figureB)
{

bool black = true, white = true; //assume mutual victory

for (int i = 0; i < figureW.size(); i++)
if (figureW[i].figure == king_w && figureW[i].dead == false) {black = false; break;}

for (int i = 0; i < figureB.size(); i++)
if (figureB[i].figure == king_b && figureB[i].dead == false) {white = false; break;}


if (black) return 1; //if black won, etc.
if (white) return 2;

return 0;
}

int countScores (vector<Figures> white)
{
int maxScore = 30;
bool foundKing = false;

for (int i = 0; i < white.size(); i++)
{
switch (white[i].figure)
{
case queen_w:
if (!white[i].dead) maxScore-=5;
break;
case rook_w:
if (!white[i].dead) maxScore-=3;
break;
case bishop_w:
if (!white[i].dead) maxScore-=3;
break;
case knight_w:
if (!white[i].dead) maxScore-=2;
break;
case pawn_w:
if (!white[i].dead) maxScore-=1;
break;
case king_w:
if (!white[i].dead) foundKing = true;
}
}

if (!foundKing) return 1;
else return 30 - maxScore;
//doesnt take losses into account >.<
}




#define MAX 4
#define ERROR exit(1);

void computeWhite (vector <Figures>, vector <Figures>, int, int*);
void computeBlack (vector <Figures>, vector <Figures>, int, int*);

//pos1, pos2, new pos1, new pos 2
vector <int> aiChooseMove(vector <Figures> white, vector <Figures> black)
{
const int level = 0;

vector <int> successes(0);
vector <int> finalReturn (0);

thread threads [4];
int results [4];

//iterate through pieces
for (int t = 0; t < black.size(); t++)
{

//////
vector <pair <int, int> > moves =  getMoves(white, black, t, false);
if (moves.size()==0) continue;

int figureX = black[t].x;
int figureY = black[t].y;
int threadCount = 0;



for (int i = 0; i < moves.size(); i++)
{
//move figure
black[t].move (moves[i].first, moves[i].second);

int killedID = -1;
for (int j = 0; j < white.size(); j++)
if (white[j].x == moves[i].first && white[j].y == moves[i].second)
{
killedID = j;
white[j].dead = true;
break;
}

threads[threadCount] = thread (computeWhite, white,black,level, &results[threadCount]);
threadCount++;

finalReturn.push_back (t);
finalReturn.push_back (moves[i].first);
finalReturn.push_back (moves[i].second);

//restore dead guy
if (killedID != -1) white[killedID].dead = false;

//restore first figure's position
black [t].x =figureX;
black [t].y = figureY;

if (threadCount == 4|| threadCount == black.size())
{
for (int i = 0; i < threadCount; i++)
{
threads[i].join();
successes.push_back (results[i]);
threadCount = 0;
}
}
   }

}//end of looping through main figures


////

//get most efficient path and return it
int min = successes[0];
int minLoc = 0;

for (int i = 1; i < successes.size(); i++)
{
if (min > successes[i])
{
min = successes[i];
minLoc = i;
}
}


vector<int> finalContainer(0);
finalContainer.push_back (finalReturn[minLoc]);
finalContainer.push_back (finalReturn[minLoc+1]);
finalContainer.push_back (finalReturn[minLoc+2]);
return finalContainer;

}



void computeBlack (vector <Figures> white, vector <Figures> black, int level, int *result)
{
level++;
const int max = MAX;
vector <int> successes(0);

//handle final output
if (level == max)
{
vector <int> output;
*result = countScores(white); //if won, basically. but if lost too... to fix
return;
}


for (int t = 0; t < black.size(); t++)
{
vector <pair <int, int> > moves =  getMoves(white, black, t, false);
if (moves.size()==0) continue;

int figureX = black[t].x;
int figureY = black[t].y;

//go through possible moves
	for (int i = 0; i < moves.size(); i++)
	{
//move figure
black[t].move (moves[i].first, moves[i].second);

int killedID = 0;
for (int j = 0; j < white.size(); j++)
if (white[j].x == moves[i].first && white[j].y == moves[i].second)
{
killedID = j;
white[j].dead = true;
}

computeWhite (white,black,level, result);
successes.push_back (*result);

//restore dead guy
white[killedID].dead = false;

//restore first figure's position
black [t].x =figureX;
black [t].y = figureY;
   }

}//end of main loop


//get most efficient path and return it
int min = successes[0];
for (int i = 1; i < successes.size(); i++)
{
if (min > successes[i])
min = successes[i];
}

*result = min;
return;
}




void computeWhite (vector <Figures> white, vector <Figures> black, int level, int* result)
{
level++;
const int max = MAX;
vector <int> successes(0);

//handle final output
if (level == max)
{
vector <int> output;
*result = countScores(white); //if won, basically. but if lost too... to fix
return;
}


for (int t = 0; t < white.size(); t++)
{
vector <pair <int, int> > moves =  getMoves(white, black, t, true);
if (moves.size()==0) continue;

int figureX = white[t].x;
int figureY = white[t].y;

//go through possible moves
	for (int i = 0; i < moves.size(); i++)
	{
//move figure
white[t].move (moves[i].first, moves[i].second);

int killedID = 0;
for (int j = 0; j < black.size(); j++)
if (black[j].x == moves[i].first && black[j].y == moves[i].second)
{
killedID = j;
black[j].dead = true;
}

computeWhite (white,black,level, result);
successes.push_back (*result);

//restore dead guy
black[killedID].dead = false;

//restore first figure's position
white [t].x =figureX;
white [t].y = figureY;
   }

}//end of main loop


//get most efficient path and return it
int min = successes[0];

for (int i = 1; i < successes.size(); i++)
{
if (min > successes[i])
min = successes[i];
}

*result = min;
return;
}