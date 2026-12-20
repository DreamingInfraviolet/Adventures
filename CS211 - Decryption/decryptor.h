#include <iostream> //console io
#include <fstream> //file io
#include <algorithm> //sort
#include <string> //strings ^^
#include <vector> //same as ArrayList(java has vectors too)
#include <map> //Just a map
#include <sstream>
#include <assert.h>
#include <forward_list>

using namespace std; //standard namespace

#define CHAR_TO_INT(c)((unsigned)((unsigned char)c))

//A generic exception to be thrown. There's probably some default one somewhere.
struct Exception
{
	string message;

	Exception(const std::string& err)
	{
		message = err;
	}

	void print()
	{
		cout << message << "\n";
	}
};


void toLowerCase(string& str)
{
	for (size_t i = 0; i < str.size(); ++i)
		str[i] = tolower(str[i]);
}

//returns a list of the words in the dictionary
vector<string> getDictionary(const char* path)
{
	//open file:
	fstream file(path);
	if (file.fail())
		throw Exception("Error opening file!");

	//declare vector and reserve space for performance:
	vector<string> dictionary;
	dictionary.reserve(20000); //guess how many words

	//variable to hold each line:
	string tmp;

	while (getline(file, tmp))
	{
		//if valid line, and not too small
		if (tmp.size() > 1)
			toLowerCase(tmp);
		dictionary.emplace_back(tmp);
	}

	return dictionary;
}

struct Match
{
	size_t dictionaryWordIndex;
	size_t codePosition;

	Match(const size_t dictionaryIndex, const size_t codePos)
	{
		dictionaryWordIndex = dictionaryIndex;
		codePosition = codePos;
	}

	string toString(const vector<string>& dictionary) const
	{
		ostringstream stream;
		stream << codePosition;
		string out = dictionary[dictionaryWordIndex] + " " + stream.str() + "\n";
		return out;
	}
};

void saveResult(vector<Match>& matches, string& filename, const vector<string>& dictionary)
{
	ofstream file(filename);
	if (!file.fail())
		throw Exception("Could not create file for saving!");

	for (auto match = matches.begin(); match != matches.end(); ++match)
		file << match->toString(dictionary);
}

string openEncodedFile(const char* path)
{
	ifstream file(path, ios::binary | ios::ate);
	if (file.fail())
		throw Exception("Could not open file!");

	size_t size = (size_t)file.tellg();
	file.seekg(0);

	string data;
	data.resize(size);
	file.read((char*)&data[0], size);

	return data;
}


vector<Match> findMatches(const string& code, const string& word, size_t wordIndex)
{
	size_t end = code.size() - word.size() + 1;

	const unsigned npos = ~0u;

	vector<Match> out;
	out.reserve(word.size());

	//Keep trying at different locations:
	for (size_t startPos = 0; startPos < end; ++startPos)
	{
		unsigned mappingRight[256] = { npos }; //From word to code
		unsigned mappingLeft[256] = { npos }; //From code to word

		memset(mappingRight, npos, sizeof(unsigned) * 256);
		memset(mappingLeft, npos, sizeof(unsigned) * 256);


		bool matches = true;

		//Check for match violations
		for (size_t iWord = 0; iWord < word.size(); ++iWord)
		{
			int wordCharacter = CHAR_TO_INT(word[iWord]);
			int codeCharacter = CHAR_TO_INT(code[startPos + iWord]);

			unsigned charMappingRight = mappingRight[wordCharacter];
			unsigned charMappingLeft = mappingLeft[codeCharacter];

			//If character is not mapped yet
			if (charMappingRight == npos)
			{

				//If other character already mapped, doesn't match:
				if (charMappingLeft != npos)
				{
					matches = false;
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
					matches = false;
					break;
				}
			}
		}

		if (matches)
		{
			out.push_back(Match(wordIndex, startPos));
		}
	}

	return out;
}



struct Mapping
{
	vector<pair<unsigned, unsigned> > mapping;

	static unsigned npos;

	Mapping()
	{

	}

	Mapping(const char* mappedFrom, const char* mappedTo, size_t len)
	{
		mapping.reserve(len);

		for (size_t i = 0; i < len; ++i)
		{
			unsigned from = CHAR_TO_INT(mappedFrom[i]);
			unsigned to = CHAR_TO_INT(mappedTo[i]);

			size_t mappingRight = npos;

			for (size_t j = 0; j < mapping.size(); ++j)
			{
				//If mapping right already exists:
				if (mapping[j].first == from)
				{
					mappingRight = j;
					assert(mapping[j].second == to);

				}
			}

			if (mappingRight == npos) //if mapping doesn't already exist:
			{
				mapping.push_back(make_pair(from, to));
			}
		}
	}

	Mapping(Mapping&& m)  _NOEXCEPT
	{
		mapping = std::move(m.mapping);
	}


};



unsigned Mapping::npos = ~0u;






class AccumulativeMapping
{
public:
	map<unsigned, unsigned> mapping;



	//Returns true if compatible. If so, augments own matching data.
	bool fuseWithCompatibleMapping(const Mapping& mp)
	{
		//For each mapping in the other list:
		vector<pair<unsigned, unsigned> > additional;
		additional.reserve(mp.mapping.size());

		size_t lim = mp.mapping.size();
		for (size_t iMp = 0; iMp < lim; ++iMp)
		{
			//Check if the mapping exists here:
			bool exists = false;

			auto mappingLocation = mapping.find(mp.mapping[iMp].first);

			if (mappingLocation == mapping.end())
			{
				additional.push_back(make_pair(mp.mapping[iMp].first, mp.mapping[iMp].second));
			}
			else
			{
				if (mappingLocation->second != mp.mapping[iMp].second)
					return false;
			}

		}

		mapping.insert(additional.begin(), additional.end());
		return true;
	}



	void applyToText(string& text)
	{
		for (size_t i = 0; i < text.size(); ++i)
		{
			auto mapLocation = mapping.find(CHAR_TO_INT(text[i]));

			if (mapLocation != mapping.end())
				text[i] = mapLocation->second;
		}
	}
};





vector<string> findPossibleWordCombinations(const string& text, vector<Match>& matches, const vector<string>& dictionary)
{
	//Sort matches according to location:
	sort(matches.begin(), matches.end(),
		[](const Match& m1, const Match& m2) {return m1.codePosition < m2.codePosition; });


	//Prepare mapping data structures:
	vector<Mapping> mappings;
	mappings.resize(matches.size());

	//Construct mappings from matches:
	for (size_t i = 0; i < matches.size(); ++i)
		mappings[i] = move(Mapping(&text[matches[i].codePosition], &dictionary[matches[i].dictionaryWordIndex][0],
		dictionary[matches[i].dictionaryWordIndex].size()));

	//Aim: Combine words with the same character mapping

	//Create matched and unmatched lists:
	vector<pair<vector<Mapping*>, AccumulativeMapping> > matchedMappings;
	vector<Mapping*> unmatchedMappings;
	unmatchedMappings.resize(mappings.size());

	//Starts with nothing being matched:
	for (size_t i = 0; i < unmatchedMappings.size(); ++i)
		unmatchedMappings[i] = &mappings[i];

	//While there are unmatched elements:
	while (unmatchedMappings.size())
	{
		//Group all mappings that match the baseMapping:
		AccumulativeMapping baseMapping;
		baseMapping.fuseWithCompatibleMapping(*unmatchedMappings.back());

		//These are the mappings that match the base. The baseMapping is ommited:
		vector<Mapping*> baseCompatibleMappings;
		baseCompatibleMappings.reserve(500);
		baseCompatibleMappings.push_back(unmatchedMappings.back());

		unmatchedMappings.pop_back();



		//Reverse for loop:
		for (size_t iUnmatched = unmatchedMappings.size() - 1; iUnmatched != size_t(-1); --iUnmatched)
		{
			bool matches = baseMapping.fuseWithCompatibleMapping(*unmatchedMappings[iUnmatched]);

			if (matches) // remove it from unmatched, and add it to the matched vector
			{
				baseCompatibleMappings.push_back(unmatchedMappings[iUnmatched]);
				unmatchedMappings.erase(unmatchedMappings.begin() + iUnmatched);
				//cout << baseMapping.mapping.size()<<"\n";
			}

		} //for

		matchedMappings.push_back(make_pair(baseCompatibleMappings, baseMapping));

		cout << matchedMappings.size() << "\n";

		string txt = text;
		matchedMappings.back().second.applyToText(txt);
		cout << txt << "\n\n\n";

	} //while

	std::cin.get();

	return{};
}


int main()
{
	try
	{

		cout << "Loading files...\n";

		vector<string> dictionaries = { "english-less-testing.txt" };
		string encoded = openEncodedFile("code.txt");


		for (auto dictionary = dictionaries.begin(); dictionary != dictionaries.end(); ++dictionary)
		{
			cout << "Constructing word possibility list...\n";

			size_t totalMatchCount = 0;


			forward_list<vector<Match> > totalMatches;

			vector<string> dictionaryContent = getDictionary(dictionary->c_str());

			for (size_t iWord = 0; iWord < dictionaryContent.size(); ++iWord)
			{
				auto matches = findMatches(encoded, dictionaryContent[iWord], iWord);
				totalMatchCount += matches.size();
				totalMatches.push_front(std::move(matches));
			}

			cout << "Determining possible word combinations...\n";


			//Now we have a linked list of vectors of matches... Turn it into a single vector.
			vector<Match> unifiedMatchList;
			unifiedMatchList.reserve(totalMatchCount);

			for (auto it = totalMatches.begin(); it != totalMatches.end(); ++it)
				unifiedMatchList.insert(unifiedMatchList.end(), it->begin(), it->end());

			//destroy forward list:
			forward_list<vector<Match> >().swap(totalMatches);



			vector<string> combinations = findPossibleWordCombinations(encoded, unifiedMatchList, dictionaryContent);

			for (auto it = combinations.begin(); it != combinations.end(); ++it)
				cout << (*it) << "\n";
		}
		cout << "\n\nDone!\n\n";
		std::cin.get();
	}




	catch (Exception& e)
	{
		e.print();
		std::cin.get();
		return 1;
	}
}