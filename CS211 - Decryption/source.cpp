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
	cerr<<msg<<endl;
	}
};


string getInput(const char* path)
{
	ifstream file(path, ios::binary | ios::ate);
	if(file.fail())
		throw Exception("Could not open file!");
	
	size_t size = file.tellg();
	file.seekg(0);
	
	string data;
	data.resize(size);
	file.read((char*)&data[0], size);
	
	return data;
}

typedef vector<pair<char,unsigned> > FrequencyTable;

FrequencyTable getFrequencies(const string& s)
{
	FrequencyTable out;
	out.resize(256);
	for (int i = 0; i < 256; ++i)
		out[i].first = i;

	for (int i = 0; i < s.size(); ++i)
		++out[CHAR_TO_INT(s[i])].second; 

	sort(out.rbegin(), out.rend(), [] (const pair<char,unsigned>& p1, const pair<char,unsigned>& p2)
								{return p1.second<p2.second;});

	return out;
}


void printFrequencies(FrequencyTable& freq)
{
	cout<<"[";
	for(size_t i = 0; i < freq.size(); ++i)
		cout<<"("<<CHAR_TO_INT(freq[i].first)<<", "<<freq[i].second<<"), ";
	cout<<"]";

}

void printLetterInitialiser(FrequencyTable& freq)
{
	cout<<"{";
	for(size_t i = 0; i < freq.size()-1; ++i)
		cout<<"\t{ "<<CHAR_TO_INT(freq[i].first)<<", '?' }, //"<<freq[i].second<<"\n";
	cout<<"\t{ "<<CHAR_TO_INT(freq.back().first)<<", '?' }\n";
	cout<<"};";

}

string mapFrequenciesToInput(const map<int, char>& mappings, const string& input)
{
	string out;
	out.resize(input.size());

	for (int i = 0; i < input.size(); ++i)
	{
		auto mapping = mappings.find(CHAR_TO_INT(input[i]));
		if(mapping==mappings.end())
			throw Exception("Character map invalid.");
		
		out[i]=mapping->second;
	}

	return out;
}


int main()
{
	try
	{
		string input = getInput("code.txt");
		FrequencyTable frequencies = getFrequencies(input);
		//printLetterInitialiser(frequencies);

		auto mappedInput = mapFrequenciesToInput(letterMapping, input);

		cout<<mappedInput;

	}
	catch (Exception& e)
	{
		e.print();
	}
}