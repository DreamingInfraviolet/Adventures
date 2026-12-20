#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <math.h>
#include <cstdio>
#include <cstdlib>

#include "ttmath/ttmath.h"

using namespace std;

typedef ttmath::Big<2,5> number;

unsigned StringToNumber (string& str)
{
return (unsigned)atoi (str.c_str());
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
return out;
}


unsigned getNoOfRings (number innerRadius, number paint)
{
static number two("2"), eight("8"), four("4");
return (unsigned)(
(ttmath::Sqrt(((two*innerRadius-1)*(two*innerRadius-1)+eight*paint))
-(two*innerRadius-1)
)/four).ToDouble();
}

int main ()
{
fstream output ("2.out", ios::out|ios::trunc);

vector <string> input = getLines ("2.in");
if (input.size()==0) return 3;

unsigned T = StringToNumber (input[0]);

for (unsigned i = 0; i < T; ++i)
{
vector<string> lineNumbers = GetWordsFromLine (input[i+1]);
if (lineNumbers.size() !=2) return 1;

number t = lineNumbers[1], radius = lineNumbers[0];

output << "Case #" << i+1 << ": ";
cerr << i<<'.';

unsigned circleCount = getNoOfRings (radius, t);

output << circleCount << '\n';
}
output.close();
cout << "DONE!";
cin.get();
}