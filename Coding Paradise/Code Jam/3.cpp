#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <algorithm>

#include "ttmath/ttmath.h"

using namespace std;

typedef ttmath::Big<2,5> BigNumber;
typedef unsigned long long number;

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



int main ()
{
fstream output ("3.out", ios::out|ios::trunc);

vector <string> input = getLines ("3.in");
if (input.size()==0) 
{
cerr << "Empty input!";
return 1;
}

unsigned T = atoi (input[0].c_str());

for (unsigned i = 0; i < T; ++i)
{
	unsigned pos = 1+i*2;
	
	unsigned mySize, enemyCount;
	
	{
	unsigned sscanError = sscanf (input[pos].c_str(), "%i %i", &mySize, &enemyCount);
	if (sscanError != 2)
	{
		cout << "Sscan fault!";
		return 2;
	}
	}
	
	vector<string> enemyStr = GetWordsFromLine (input[pos+1]);

	vector<number>enemies;
	for (unsigned i = 0; i < enemyStr.size(); ++i)
		enemies.push_back (strtoull (enemyStr[i].c_str(), NULL, 0));

		sort (enemies.begin(), enemies.end());
		
		for (unsigned i = 0; i <	senemies.size(); ++i) cout << enemies[i]<<'.';cout<<"\n";
		
		output << "Case #" << i+1 << ": ";
		
		unsigned operationCounter = 0;
		
		while (true)
		{
			if (enemies.size()==0) break;
			
			//	for (unsigned i = 0 ; i < enemies.size(); ++i)	cout << enemies[i];
			//cout <<	"\n"<<mySize<<"\n";
			
			
			if (enemies[0] < mySize) //If absorbable
			{
				mySize+=enemies[0];
				enemies.erase (enemies.begin(), enemies.begin()+1);
			}
			else //Do operation!
			{
				operationCounter++;
				
				if (mySize==1)
				{
					enemies.erase (enemies.begin(), enemies.begin()+1);	
				}
				
				else {
				number newMonsterHealth = mySize-1;
				enemies.insert (enemies.begin(), newMonsterHealth);
						}
			}
			
		
		}
		output << operationCounter <<	"\n";
}


output.close();
cout << "DONE!";
cin.get();
}