#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdio>
#include <stdlib.h>
#include <algorithm>
#include <map>

#define WRITE outputf
//#include "ttmath/ttmath.h"

using namespace std;

fstream outputf ("2.out", ios::out|ios::trunc);

//typedef ttmath::Big<2,5> BigNumber;
typedef unsigned long long number;

typedef long double flt;

typedef vector<pair<number, number> > PointMap;

bool found (const PointMap& stuff, const pair<number, number>& search)
{
for (unsigned i = 0; i < stuff.size(); ++i)
{
if (stuff[i] == search) return true;
}
return false;
}

void grow (PointMap& point, number x, number y)
{
unsigned initialSize = point.size();

for (unsigned i =0; i < point.size(); ++i)
{

if (point[i].first+1!=x && !found (point, pair<number, number> (point[i].first+1, point[i].second)))
 point.push_back (make_pair (point[i].first+1, point[i].second));

if (point[i].second+1!=y && !found (point, pair<number, number> (point[i].first, point[i].second+1)))
 point.push_back (make_pair (point[i].first, point[i].second+1));
}
point.erase(point.begin(), point.begin()+initialSize);
}


vector<string> getLines (const char path [])
{
fstream file (path, ios::in);

if (!file)
{
cout << "Error opening " << path;
return vector<string>(0);
}


string temp;
vector<string> output;

while (getline (file, temp))
{
output.push_back (temp);
}

return output;
}


void createField (number x, number y, number mineCount)
{
vector<vector<char> > output (x, vector<char>(y, '.'));

PointMap growPoints;
growPoints.push_back (make_pair(0,0));
unsigned growPointPos = 0; 

if (mineCount != 0)
{
//place mines
unsigned minesPlaced = 0;
while (true)
{
for (unsigned j = 0; j < growPoints.size(); j++)
{
	output[growPoints[j].first][growPoints[j].second] = '*';
	minesPlaced++;
	if (minesPlaced == mineCount) goto BreakFreeOfLoop;
}

grow (growPoints, x, y);
}
}
BreakFreeOfLoop:

output[x-1][y-1] = 'c';

bool valid = true;
number freeSpaces = x*y-mineCount;

if (freeSpaces == 1 || mineCount == 0 || x == 1 || y == 1) valid = true;
else
{
	do
	{
	pair <number, number> pos1 = make_pair (x-1, y-1);
	do
	{
		pos1.first--;
	}
	while (pos1.first!=0 && output[pos1.first][pos1.second] != '*');
	
	if (output[pos1.first][pos1.second] == '*')
		pos1.first++;
		if (output[pos1.first][pos1.second-1] == '*' && pos1.first+1 != x &&	output[pos1.first+1][pos1.second-1] == '*')
		{
			valid = false;
			break;
		}
	
		//reset for next
		pos1 = make_pair (x-1, y-1);
	do
	{
		pos1.second--;
	}
	while (pos1.second!=0 && output[pos1.first][pos1.second] != '*');
	
	
		if (output[pos1.first][pos1.second] == '*')
          pos1.second++;

		if (output[pos1.first-1][pos1.second] == '*' && (pos1.second+1 != y && output[pos1.first-1][pos1.second+1] == '*'))
		{
			valid = false;
			break;
		}

		
	}
	while(false);
}

if (!valid)
{
	WRITE << "Impossible\n";
	return;
}

//print board
for (unsigned i = 0; i < x; ++i)
{
for (unsigned j = 0; j < y; ++j)
{
WRITE << output[i][j];
}
WRITE << "\n";
}

}


vector<string> GetWordsFromLine (const string& line)
{
vector<string> out (0);


unsigned lastSpace = 0;

for (unsigned i = 0; i < line.size(); i++)
{
   if (line[i] == ' ' || i == line.size()-1)
   {
       if (i == line.size()-1) i++;
       string word = line.substr(lastSpace, i-lastSpace);
       if (word.size()!=0) out.push_back (word);
       lastSpace = i+1;
   }
}
if (out.size()!=0) return out;
else return vector<string>(1,"ERROR");
}


//League of Legend


int main ()
{
outputf.precision (12);


vector <string> input = getLines ("2.in");
if (input.size()==0) 
{
cerr << "Empty input!";
return 1;
}

unsigned T = atoi (input[0].c_str());

for (unsigned i = 0; i < T; ++i)
{
WRITE << "Case #" << i+1<< ":\n";

//87 error

vector<string> words = GetWordsFromLine (input[i+1]);

number x = strtoull (words[0].c_str(), NULL, 0);
number y = strtoull (words[1].c_str(), NULL, 0);
number mineCount = strtoull(words[2].c_str(), NULL, 0);



	createField (x,y,mineCount);

//cout <<x<<" "<<y<<" "<<mineCount<<"\n";
/*
so much fun, lets start from scratch, 
*/
}


outputf.close();
std::cout << "DONE!";
cin.get();
}