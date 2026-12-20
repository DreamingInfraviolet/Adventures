#include <iostream>
#include <vector>
#include <math.h>
#include <string>
#include <algorithm>
#include <map>
#include <random>
#include <time.h>
#include <fstream>
#include <thread>

//#include "MiscFunctionsDrak.h"

using namespace std;



void toLowerCase_void (string& text)
{
	for (unsigned i = 0; i < text.length(); i++)
	{
		text[i] = tolower (text[i]);
	}
	if (text[text.length()-1] != '\0') text += '\0';
}

void getAlphabet(const string& text, vector <pair<char,unsigned>>* output)
{
	map<char,unsigned> list;

	for (unsigned i = 0; i < text.size(); i++)
	{
		char character = tolower (text[i]);

		map <char, unsigned>::iterator it = list.find(character);

		if (it == list.end())
			list.insert (pair<char,unsigned> (character, 1));
		else
			++(it->second);
	}


	for (map<char,unsigned>::const_iterator it = list.begin(); it != list.end(); ++it)
	{
		output->push_back (pair<char,unsigned>	(it->first, it->second));
	}

}

//Returns first instance pos, and then the pos AFTER the last one :3
pair < int, int >getRangeForNGram(const vector < pair < string, unsigned>>&list,
	const string & head)
{

	// Use a binary tree B-)

	unsigned int startPos = list.size() / 2;
	unsigned int loopCounter = 0;
	unsigned int step = startPos;
	//55
	string substring =
		list[startPos].first.substr(0, list[startPos].first.size() - 1);

	do
	{
		step = step / 2;
		step = (step == 0) ? 1 : step;

		if (startPos == 0) return pair <int,int> (-1,-1);

		if (substring.compare(head) >= 0)
		{
			startPos = startPos - step;
		}
		else
		{
			startPos = startPos + step;
		}


		if (loopCounter > list.size()  || startPos == list.size())
			return pair < int, int >(-1, -1);

		substring = list[startPos].first.substr(0, list[startPos].first.size() - 1);

		loopCounter++;
	}
	while (substring != head);

	unsigned endPos = startPos;

	while (list[startPos].first.substr (0, list[startPos].first.size() - 1) == head && startPos != -1)
	{
		startPos--;
		if (startPos == 0) break;
	}
	startPos++;

	while (list[endPos].first.substr(0, list[endPos].first.size() - 1) == head)
	{
		endPos++;
		if (endPos == list.size()) break;
	}

	return pair < unsigned, unsigned >(startPos, endPos);
}

// Level = how many characters back to go. 3 is chance of a after bc, etc.
void GetFrequencyVec(const string& text, vector < pair < string, unsigned>>*  frequencyVec, unsigned level)
{

	if (level == 0)
	{
		cout << "0 level set for getting frequency map...\n";
	}

	// string alphabet = getAlphabet (text);


	{
		map < string, unsigned >frequencyMap;


		// Populate map
		map < string, unsigned >::iterator it;

		for (unsigned i = 0; i < text.size() - level; i++)
		{
			string ngram;
			for (unsigned k = 0; k < level; k++)
				ngram += text[i + k];

			it = frequencyMap.find(ngram);

			if (it == frequencyMap.end())
				frequencyMap.insert (pair<string,unsigned> (ngram, 1));
			else
				it->second = it->second + 1;
		}

		// Replace map with vector
		for (map < string, unsigned>::const_iterator it = frequencyMap.begin();
			it != frequencyMap.end(); ++it)
			frequencyVec->push_back(pair < string, unsigned>(it->first, it->second));

	}	 // deletes map

}

int  getRandomNumber (int min, int max)
{
	static unsigned counter = 1;
	srand (((unsigned int)time(0))*(counter)*(counter%3+1));
	++counter;
	return min + rand() %	(max-min+1);
}

char pickRandomLetter (const vector<pair<char,unsigned>>& list, unsigned totalCount)
{
	unsigned randNum = getRandomNumber (0, totalCount-1);
	unsigned offset = 0;

	for (unsigned i = 0; i < list.size(); i++)
	{
		offset += list[i].second;

		if (randNum <= offset) return list[i].first;
	}

	return '?'; //If error
}

string pickRandomHead (vector<pair<string,unsigned>>& list)
{

	unsigned totalCount = 0;

	//Get total head count:
	for (unsigned i = 0; i < list.size(); i++)
		totalCount += list[i].second;


	unsigned randNum = getRandomNumber (1, totalCount);
	unsigned offset = 0;

	for (unsigned i = 0; i < list.size(); i++)
	{
		offset += list[i].second;

		if (randNum <= offset)
		{
			return list[i].first;
			break;
		}
	}
return "";
}


char pickNextLetter (const string& lastChars, const vector<pair<string,unsigned>>& list, const vector <pair<char,unsigned>>& alphabet,  unsigned alphabetSize)
{
	pair<int,int> interval = getRangeForNGram(list, lastChars);

	//If not found:
	if (interval.first == -1)
	{
		return pickRandomLetter (alphabet, alphabetSize);
	}

	//Get total count in range:
	unsigned int totalCount = 0;
	for (int i = interval.first; i < interval.second; i++)
	{
		totalCount += list[i].second;
	}


	unsigned randNum = getRandomNumber (1, totalCount);
	unsigned offset = 0;
	char output = 'N';

	for (int i = interval.first; i < interval.second; i++)
	{
		offset += list[i].second;
		if (randNum <= offset)
		{
			output = list[i].first[list[i].first.size()-1];
			break;
		}
	}

	return output;
}



string readFile (const char path [])
{
	ifstream in (path, ios::in | ios::binary);

	if (!in)
		{
			cout << "Could not load file! (" << path << ')' << "\n";
			return string ("ERROR");
		}

	string contents;
	in.seekg (0, ios::end);
	contents.resize (in.tellg());
	in.seekg (0, ios::beg);
	in.read (&contents[0], contents.size());
	in.close();

	return contents;
}





unsigned clamp(unsigned value, unsigned min, unsigned max) {
		if (value > max)
			return max;
		else if (value < min)
			return min;
		else
			return value;
	}


inline void eraseChars (string& a, string characters = "")
{

//Deletes selected characters. If reverse == true, only keep characters.

int pos = 0;


for (unsigned int i = 0; i < characters.length(); i++)
{
while (true)
{
pos = a.find (characters[i], pos);
if (pos != string::npos) a.erase (pos, 1);
else break;
}

pos = 0; //reset for next char

}

}


void saveSetupData (const char path [], vector<pair<string,unsigned>>& list, vector <pair<char,unsigned>>& alphabet)
{
	fstream file (path, ios::out | ios::binary | ios::trunc);
	
	file.seekp (0);
	
	unsigned listSize = list.size();
	unsigned alphaSize = alphabet.size();
	
	file.write ((char*)&listSize, sizeof(unsigned));
	file.write ((char*)&alphaSize, sizeof(unsigned));

	file.write ((char*)&list[0], listSize*sizeof(list[0]));
	
	
	file.write ((char*)&alphabet[0], alphaSize*sizeof(alphabet[0]));
	
	
	unsigned listMemory = sizeof(list[0]);
	unsigned alphaMemory = sizeof(alphabet[0]);
	
	file.write ((char*)&listMemory, sizeof(unsigned));
	file.write ((char*)&alphaMemory, sizeof(unsigned));
	
	file.close();
			
}

void loadSetupData (const char path [], vector<pair<string,unsigned>>& list, vector <pair<char,unsigned>>& alphabet)
{
	fstream file (path, ios::in | ios::binary | ios::app);
	
	unsigned fileSize = (unsigned)file.tellp();
	
	
	unsigned listSize, alphaSize;
	unsigned listMemory, alphaMemory;
	
	file.seekg (fileSize-2*sizeof(unsigned));
	
	file.read ((char*)&listMemory, sizeof(unsigned));
	file.read ((char*)&alphaMemory, sizeof(unsigned));
	
	file.seekg(0);
	
	file.read ((char*)&listSize, sizeof(unsigned)); //Char*, streamsize
	file.read ((char*)&alphaSize, sizeof(unsigned));
	
	cout << alphaMemory <<	"		"	<<	alphaSize;
	
	list.clear();
	alphabet.clear();
	
	list.resize (listSize, pair<string,unsigned>	("   ",0));
	alphabet.resize (alphaSize, pair<char,unsigned>('.',0));
	
	file.read ((char*)&list[0], listMemory*listSize);
	file.read ((char*)&alphabet[0], alphaMemory*alphaSize);
		
	file.close();
			
}





int main()
{


cout <<	"Setting up...\n";



	string text = readFile ("Light.h");
	toLowerCase_void (text);
	eraseChars (text, "\n\r:\"'^�$%^*");
	


if (text.size() == 0)
{cout <<	"Invalid file type!";
return 1;
}

	/*
	ofstream corpus ("big.txt");
	corpus << text;
	corpus.close();
	*/

	vector<pair<string,unsigned>> list;
	vector <pair<char,unsigned>> alphabet;

	unsigned level = 2;

	thread ReadList (GetFrequencyVec, text, &list, level);
	thread readAlphabet (getAlphabet, text, &alphabet);

	ReadList.join();
	readAlphabet.join();
	
for (unsigned i = 0; i < list.size(); i++) cout << list[i].first <<	"  "	<<	list[i].second <<	'	';
cout <<	"\n\n";

	saveSetupData ("MarkovPreprocessing.bin", list, alphabet);
	
	loadSetupData ("MarkovPreprocessing.bin", list, alphabet);
	cout <<	"Saved!\n\n";

for (unsigned i = 0; i < list.size(); i++) cout << list[i].first <<	"  "	<<	list[i].second <<	'	';


	string lastChars = pickRandomHead(list);
	lastChars = lastChars.substr (0,level-1);
	

	string generatedText = lastChars;

	unsigned searchInterval = 500;
	int count = -1;
	string searchFor = readFile ("searchstring.txt");

	unsigned limit = 20;
	
	cout <<	"Processing!\n\n";

	do
	{
	for (unsigned i = 0 ; i <searchInterval; i ++)
	{
		generatedText += pickNextLetter (lastChars, list, alphabet, text.size());

		//lastChars = generatedText.substr (generatedText.size()-2, 2);
		lastChars.erase (0,1);
		lastChars += generatedText [generatedText.size()-1];
	}
	--count;
	--limit;
	}
	while (generatedText.find (searchFor ,clamp (searchInterval*count-searchFor.size(), 0, generatedText.size())) == string::npos && limit !=0);

	//Do last more time...
		for (unsigned i = 0 ; i <searchInterval; i ++)
	{
		generatedText += pickNextLetter (lastChars, list, alphabet, text.size());

		//lastChars = generatedText.substr (generatedText.size()-2, 2);
		lastChars.erase (0,1);
		lastChars += generatedText [generatedText.size()-1];
	}
	//


	ofstream outputFile ("GeneratedText.txt");
	outputFile << generatedText;
	outputFile.close();


	cout << generatedText;
	//cout <<	testRange.first	<<	"	 "	<<	testRange.second	<<	'\n';
	//	for (unsigned i = 0; i < list.size(); i++)
	//cout << list[i].first << "  " << list[i].second << "  " << i << '\n';

	cin.get();
}