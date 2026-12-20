#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <cctype>
#include <time.h>
//#include <sstream>
//#include "MiscFunctionsDrak.h"
#include <cstdlib>
#include "wordsdrak.h"
using namespace std;

#define BEGIN_BENCHMARK clock_t startTime = clock();
#define END_BENCHMARK {cout << double( clock() - startTime ) / (double)CLOCKS_PER_SEC<< " seconds." << endl;}

/*
bool isblank (char character)
{
	if (character == ' ' || character == '	') return true;
	else									   return false;
}
*/

string loadFileToString (const string& name, bool preserveNewLine = false)
{
ifstream file (name);
string temp;
string text;

while (getline (file, temp))
{text+=temp;
if (preserveNewLine) text += '\n';
}

return text;
}



/*

template <class T>
void sentenceDetails (const string& text, T& averageSize, int& noOfSentences)
{
	unsigned size = text.length();

	noOfSentences = 0;
	unsigned previousSentencePos = 0;
	unsigned lengthOfSentences = 0;

	for (unsigned int i = 0; i < size; i++)
	{
		if ((text[i] == '.' || text[i] == '!' || text[i] == '?') && //If marks end of sentence
			(
			text[i+1] != '.' && text[i+2] != '.' && text[i+3] != '.' &&
			text[i+1] != '!' && text[i+2] != '!' && text[i+3] != '!' &&
			text[i+1] != '?' && text[i+2] != '?' && text[i+3] != '?'
			)
		   )


		{
			//Add sentence length to the number to be averaged.
            for (unsigned int j = previousSentencePos; j < i; j++) if (isalpha (text[j])) lengthOfSentences++;
			previousSentencePos = i;

			//Increment sentence count, after ensuring it's a sentence.
			if (text[i+1] != '.' || text[i+2] != '.') noOfSentences++;
		}
	
	}

	if (noOfSentences == 0) //If no full stops, only once sentence.
		{
		noOfSentences = 1;
		averageSize = text.length();
		}


	else averageSize = (double)lengthOfSentences / noOfSentences;
}
*/





int main ()
{
cout.precision (15);
//Load files :3
//string text = loadFileToString ("toanalyse.txt");
//string sample = loadFileToString ("big.txt");
cout << "loading...\n";




//Prepare main word list ^^

WordList sample;//= getWordList (sample);
//wordList.save("WordList.txt");
sample.load ("WordList.txt");
sample.getTotal();


//Temporary string to compare ^^
string text = "Hey hey hey, smoke weed every day ^^";

WordList toAnalyse = getWordList (text);
toAnalyse.save ("toanalyse.txt");
text.clear();

double freqOffset = 0;


cout << "\n\nEnd :3";
cin.get();
}