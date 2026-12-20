#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

#include "letterMapping.h"

#define CHAR_TO_INT(c)((unsigned)((unsigned char)c))

struct Exception
{
	string msg;
	Exception(const string& str)
	{
		msg = str;
	}

	void print()
	{
		cerr << msg << endl;
	}
};



void toLowerCase(string& str)
{
	for (size_t i = 0; i < str.size(); ++i)
		str[i] = tolower(str[i]);
}




string getInput(const char* path)
{
	ifstream file(path, ios::binary | ios::ate);
	if (file.fail())
		throw Exception("Could not open file!");

	size_t size = file.tellg();
	file.seekg(0);

	string data;
	data.resize(size);
	file.read((char*)&data[0], size);

	return data;
}

typedef vector<pair<char, unsigned> > FrequencyTable;

FrequencyTable getFrequencies(const string& s)
{
	FrequencyTable out;
	out.resize(256);
	for (int i = 0; i < 256; ++i)
		out[i].first = i;

	for (size_t i = 0; i < s.size(); ++i)
		++out[CHAR_TO_INT(s[i])].second;

	sort(out.rbegin(), out.rend(), [](const pair<char, unsigned>& p1, const pair<char, unsigned>& p2)
	{return p1.second<p2.second; });

	return out;
}


void printFrequencies(FrequencyTable& freq)
{
	cout << "[";
	for (size_t i = 0; i < freq.size(); ++i)
		cout << "(" << CHAR_TO_INT(freq[i].first) << ", " << freq[i].second << "), \n";
	cout << "]\n";

}


void printCharFrequencies(FrequencyTable& freq)
{
	cout << "[";
	for (size_t i = 0; i < freq.size(); ++i)
		cout << "(" << (freq[i].first) << ", " << freq[i].second << "), \n";
	cout << "]\n";

}

void printLetterInitialiser(FrequencyTable& freq)
{
	cout << "{";
	for (size_t i = 0; i < freq.size() - 1; ++i)
		cout << "\t{ " << CHAR_TO_INT(freq[i].first) << ", '?' }, //" << freq[i].second << "\n";
	cout << "\t{ " << CHAR_TO_INT(freq.back().first) << ", '?' }\n";
	cout << "};";

}

string mapFrequenciesToInput(const map<int, char>& mappings, const string& input)
{
	string out;
	out.resize(input.size());

	for (size_t i = 0; i < input.size(); ++i)
	{
		auto mapping = mappings.find(CHAR_TO_INT(input[i]));
		if (mapping == mappings.end())
			throw Exception("Character map invalid.");

		out[i] = mapping->second;
	}

	return out;
}


void printFileFrequency(const char* path)
{
	string input = getInput(path);
	FrequencyTable frequencies = getFrequencies(input);
	printCharFrequencies(frequencies);
}


struct Word
{
	string word;
	int frequency;

	Word(const string& s, int id_)
	{
		word = s;
		
		char buffer[512];

		sscanf(s.c_str(), "%s %d", buffer, &frequency);

		word = string(buffer);
		toLowerCase(word);
	}
};


vector < Word > loadDictionary(const char* path)
{
	ifstream file(path);
	if (file.fail())
		throw Exception("Could not open file!");

	vector < Word > out;

	string tmp;
	int counter = 0;
	while(getline(file, tmp))
	{
		out.emplace_back(tmp, ++counter);
	}
	return out;
}





bool matches(const string& code, const string& word)
{
	size_t end = code.size() - word.size() + 1;

	if (code.size() != word.size())
		return 0;

	const unsigned npos = ~0u;

		unsigned mappingRight[256] = { npos }; //From word to code
		unsigned mappingLeft[256] = { npos }; //From code to word

		memset(mappingRight, npos, sizeof(unsigned) * 256);
		memset(mappingLeft, npos, sizeof(unsigned) * 256);


		bool matches = true;

		//Check for match violations
		for (size_t iWord = 0; iWord < word.size(); ++iWord)
		{
			int wordCharacter = CHAR_TO_INT(word[iWord]);
			int codeCharacter = CHAR_TO_INT(code[iWord]);

			unsigned charMappingRight = mappingRight[wordCharacter];
			unsigned charMappingLeft = mappingLeft[codeCharacter];

			//If character is not mapped yet
			if (charMappingRight == npos)
			{

				//If other character already mapped, doesn't match:
				if (charMappingLeft != npos)
				{
					return false;
					break;
				}
				else //map
				{
					mappingRight[wordCharacter] = codeCharacter;
					mappingLeft[codeCharacter] = wordCharacter;
				}
			}
			else //If character was already mapped
			{
				//If mappings disagree:
				if (charMappingRight != codeCharacter || charMappingLeft != wordCharacter)
				{
					return false;
					break;
				}
			}
		}
		return true;
}


vector<Word> findMatchingWords(vector<Word>& dictionary, string word)
{
	vector<Word> out;

	for (size_t i = 0; i < dictionary.size(); ++i)
	{
		if (matches(dictionary[i].word, word))
			out.push_back(dictionary[i]);
	}

	return out;
}


int main()
{
	try
	{
		//freopen("out.txt", "w", stdout);
		string input = getInput("encoded.txt");
		auto frequencies = getFrequencies(input);

		auto mappedInput = mapFrequenciesToInput(letterMapping, input);

		auto dictionary = loadDictionary("finnish.txt");

	
		while (true)
		{
			cout << "\n\nWord, id, frequency. q to quit\n\n";
			string word;
			cin >> word;
			if (word == "q")
				break;

			auto words = findMatchingWords(dictionary, word);

			//sort(words.begin(), words.end(), [](const Word& w1,
			//	const Word& w2) {return w1.frequency < w2.frequency; });

			sort(words.begin(), words.end(), [](const Word& w1,
				const Word& w2){return w1.frequency < w2.frequency; });
			for (size_t i = 0; i < words.size(); ++i)
				cout << words[i].word<<" "<<words[i].frequency << "\n";
		}


		cout << "\n\n\n"<<mappedInput;
		cin.ignore();
		cin.get();

	}
	catch (Exception& e)
	{
		e.print();
		cin.ignore();
		cin.get();
	}
}