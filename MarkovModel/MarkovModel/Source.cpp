#include <algorithm>
#include <thread>
#include <vector>
#include <iostream>
#include <fstream>
#include <map>
#include <random>
#include <chrono>

#include "Source.h"

#define DEBUG_

template <class ElemType> std::pair < ElementList<ElemType>, ElemType > ElementList<ElemType>::split()
{
	std::pair < ElementList, ElemType > out;
	out.first.list = list;
#ifdef DEBUG_
	if (list.size() < 2)
	{
		std::cerr << "Error in split(): list size < 2.\n";
		return out;
	}
#endif
	out.second = list[list.size() - 1];
	out.first.list.pop_back();
	return out;
}
template <class ElemType> ElementList<ElemType> ElementList<ElemType>::sublistLen(unsigned pos, unsigned len) const
{
	ElementList out;
	out.list.reserve(len);

#ifdef DEBUG_
	{
		if (list.size() <= pos || list.size() < pos + len)
		{
			std::cerr << "SublistLen out of range.\n";
			return out;
		}
	}
#endif

	for (unsigned i = pos, j = 0; j < len; ++i, ++j) // && i < list.size()
		out.list.push_back(list[i]);
	return out;
}
template <class ElemType> ElementList<ElemType> ElementList<ElemType>::lastChars(unsigned count)
{
	return sublistLen(list.size() - count, count);
}

template <class ElemType> bool ElementList<ElemType>::operator < (const ElementList<ElemType>& elem) const
{

#ifdef DEBUG_
	if (list.size() != elem.list.size()) std::cerr << "MG: " << " Mismatching size! " << list.size() << " " << elem.list.size() << "\n";
#endif
	int comparison = 0;
	for (unsigned i = 0; i < list.size(); ++i)
		comparison += (list[i]<elem.list[i]) ? -1 : 1;
	return (comparison < 0);
}
template <class ElemType> bool ElementList<ElemType>::operator >(const ElementList<ElemType>& elem) const
{
	int comparison = 0;
#ifdef DEBUG_
	if (list.size() != elem.list.size()) std::cerr << "MG: " << __FILE__ << ": " << __LINE__ << " Mismatching size!\n";
#endif
	for (unsigned i = 0; i < list.size(); ++i)
		comparison += (list[i]<elem.list[i]) ? -1 : 1;
	return (comparison > 0);
}


template<class ElemType> NGramSubcontainer<ElemType>::NGramSubcontainer()
{
	totalProbability = 0;
}
template<class ElemType> NGramSubcontainer<ElemType>::NGramSubcontainer(const ElemType *e)
{
	totalProbability = 0;
	elements[*e] = 1;
}
template <class ElemType> void NGramSubcontainer<ElemType>::insert(const ElemType *e)
{
	auto pos = elements.find(*e);
	if (pos == elements.end())
		elements[*e] = 1;
	else
		++(pos->second);
	++totalProbability;
}

template <class ElemType> NGramContainer<ElemType>::~NGramContainer()
{
	clear();
}
template <class ElemType> void NGramContainer<ElemType>::clear()
{
	list.clear();
}
template <class ElemType> void NGramContainer<ElemType>::insert(const std::pair<ElementList<ElemType>, ElemType> &in)
{
	auto it = list.find(in.first);
	if (it == list.end())
		list[in.first] = NGramSubcontainer<ElemType>(&in.second);
	else
		it->second.insert(&in.second);
}

unsigned Random(unsigned min, unsigned max)
{
	using namespace std;
	static mt19937 generator;
	uniform_int_distribution<unsigned> dist(min, max);
	generator.seed(rand()%chrono::system_clock::now().time_since_epoch().count()+3*rand()%40);
	return dist(generator);
}


template <class ElemType> MarkovGenerator<ElemType>::MarkovGenerator()
{
}
template <class ElemType> unsigned MarkovGenerator<ElemType>::getAlphabetCount(std::map < ElemType, unsigned >*alphabet)
{
	unsigned count = 0;
	for (auto it = alphabet->begin(); it != alphabet->end(); ++it)
	{
		count += it->second;
	}
	return count;
}

template <class ElemType> ElemType MarkovGenerator<ElemType>::probabilitySelect(Iter<ElemType> *it1,
	Iter<ElemType> *it2, unsigned total) //Bug here?
{
	unsigned randNum;
	if (total > 0)
		randNum = Random(1, total);
	else randNum = 0;

	unsigned offset = 0;

	while (it1->iter != it2->iter)
	{
		offset += it1->iter->second;
		if (randNum <= offset)
		{
			return it1->iter->first;
			break;
		}
		++(it1->iter);
	}
	return it1->iter->first;
}

template <class ElemType> ElemType MarkovGenerator<ElemType>::nextElement()
{
	tempIt1.iter = alphabet.begin();
	tempIt2.iter = alphabet.end();

	return probabilitySelect(&tempIt1, &tempIt2, alphabetCount);
}

template <class ElemType> ElemType MarkovGenerator<ElemType>::nextElement(ElementList<ElemType>& lastString)
{
	if (level>lastString.list.size())
		return nextElement();

	ElementList<ElemType> ending = lastString.lastChars(level-1);
	typename std::map < ElementList<ElemType>, NGramSubcontainer<ElemType>>::iterator it = ngrams.list.find(ending);
	if (it == ngrams.list.end())
	{
		return nextElement();
	}
	else
	{
		tempIt1.iter = it->second.elements.begin();
		tempIt2.iter = it->second.elements.end();
		return probabilitySelect(&tempIt1, &tempIt2, it->second.totalProbability);
	}
}

template <class ElemType> void MarkovGenerator<ElemType>::clean()
{
	data.list.clear();
}
template <class ElemType> void MarkovGenerator<ElemType>::clear()
{
	data.list.clear();
	alphabet.clear();
	ngrams.clear();
}

template <class ElemType> void MarkovGenerator<ElemType>::CreateNGrams(const ElementList<ElemType> * data, NGramContainer<ElemType> * ngrams, unsigned level)
{
	ngrams->clear();
	unsigned lim = data->list.size() - level;
	for (unsigned i = 0; i < lim; ++i)
	{
		ngrams->insert(data->sublistLen(i, level).split());
	}
}

template <class ElemType> void MarkovGenerator<ElemType>::CreateAlphabet(const ElementList<ElemType> * data, std::map < ElemType, unsigned >*alphabet, bool AcceptElem(const ElemType&))
{
	using namespace std;

	for (unsigned i = 0; i < data->list.size(); ++i)
	{
		if (AcceptElem != nullptr && !AcceptElem((data->list)[i])) continue;
		auto elemLocation = alphabet->find((data->list)[i]);
		if (elemLocation == alphabet->end())
			(*alphabet)[(data->list)[i]] = 1;
		else
			++(elemLocation->second);
	}

	alphabetCount = getAlphabetCount(alphabet);
}

template <class ElemType> bool MarkovGenerator<ElemType>::ReadInput(const char path[], ElementList < ElemType > *data, bool AcceptElem(const ElemType&),
	unsigned startOffset, long elemCount)
{
	using namespace std;

	fstream file(path, ios::in | ios::binary | ios::app);
	if (!file)
	{
		cerr << "Could not open " << path << "!\n";
		return false;
	}
	unsigned toRead =
		(elemCount ==
		-1) ? (unsigned)file.tellg() : min((unsigned)(elemCount * sizeof(ElemType)), (unsigned)file.tellg());
	toRead -= toRead % sizeof(ElemType) + startOffset;
	elemCount = toRead / sizeof(ElemType);

	ElemType* buffer = new char[toRead];

	file.seekg(startOffset);
	file.read((char*)buffer, toRead);

	if (AcceptElem != nullptr)
	for (unsigned i = 0; i < toRead; i += sizeof(ElemType))
	{
		if (AcceptElem(buffer[i])) data->list.push_back(buffer[i]);
	}
	else
	for (unsigned i = 0; i < toRead; i += sizeof(ElemType))
	{
		data->list.push_back(buffer[i]);
	}

	delete[] buffer;

	return true;
}


template <class ElemType> bool MarkovGenerator<ElemType>::process(const char path[], unsigned level, bool AcceptElem(const ElemType&),
	unsigned startOffset, long elemCount, bool clean_)
{
	clear();
	setLevel(level);

	if (!ReadInput(path, &data, AcceptElem, startOffset, elemCount)) return false;
	if (data.list.size() < level)
	{
		std::cerr << "MG: Level bigger than input size. Aborting...\n";
		return false;
	}
	CreateAlphabet(&data, &alphabet, AcceptElem);
	CreateNGrams(&data, &ngrams, level);

	if (clean_)
		clean();

	loaded = true;
	return true;
}

template <class ElemType> bool MarkovGenerator<ElemType>::processStr(const std::string& str, unsigned level, bool AcceptElem(const ElemType&), bool clean_)
{
	clear();
	setLevel(level);

	unsigned toRead = str.size() - str.size() % sizeof(ElemType);
	unsigned elemCount = toRead / sizeof(ElemType);

	if (elemCount < level)
	{
		std::cerr << "MG: Level bigger than input size. Aborting...\n";
		return false;
	}

	if (AcceptElem != nullptr)
	{
		for (unsigned i = 0; i < elemCount; ++i)
			if (AcceptElem(*(ElemType*)&str[i*sizeof(ElemType)])) data.list.push_back(*(ElemType*)&str[i*sizeof(ElemType)]);
	}
	else
	{
		for (unsigned i = 0; i < elemCount; ++i)
			data.list.push_back(*(ElemType*)&str[i*sizeof(ElemType)]);
	}


	CreateAlphabet(&data, &alphabet, AcceptElem);
	CreateNGrams(&data, &ngrams, level);

	if (clean_)
		clean();

	loaded = true;
	return true;
}

template <class ElemType> void MarkovGenerator<ElemType>::setLevel(unsigned l)
{
	level = (l<3) ? 2 : l;
}


template <class ElemType> bool MarkovGenerator<ElemType>::save(const char* path)
{
	using namespace std;
	fstream file(path, ios::out | ios::trunc | ios::binary);

	if (file.fail())
	{
		cerr << "Could not open " << path << "\n";
		return false;
	}

	unsigned alphasize = alphabet.size();
	unsigned ngramsize = ngrams.list.size();
	unsigned tempunsigned;

	file.write((char*)&alphasize, sizeof(unsigned));
	file.write((char*)&ngramsize, sizeof(unsigned));
	file.write((char*)&level, sizeof(unsigned));
	file.write((char*)&alphabetCount, sizeof(unsigned));

	//alphabet
	for (auto it = alphabet.begin(); it != alphabet.end(); ++it)
	{
		file.write((char*)&it->first, sizeof(ElemType));
		file.write((char*)&it->second, sizeof(unsigned));
	}

	//ngrams
	for (auto it = ngrams.list.begin(); it != ngrams.list.end(); ++it)
	{
		//elemlist
		tempunsigned = it->first.list.size();
		file.write((char*)&tempunsigned, sizeof(unsigned));
		for (unsigned i = 0; i < it->first.list.size(); ++i)
		{
			file.write((char*)&it->first.list[i], sizeof(ElemType));
		}
		//ngramsubcontainer
		file.write((char*)&it->second.totalProbability, sizeof(unsigned));
		//elements
		tempunsigned = it->second.elements.size();
		file.write((char*)&tempunsigned, sizeof(unsigned));
		for (auto it2 = it->second.elements.begin(); it2 != it->second.elements.end(); ++it2)
		{
			file.write((char*)&it2->first, sizeof(ElemType));
			file.write((char*)&it2->second, sizeof(unsigned));
		}
	}
	file.close();
	return true;
}








template <class ElemType> bool MarkovGenerator<ElemType>::load(const char* path)
{
	using namespace std;
	fstream file(path, ios::in | ios::binary);

	if (file.fail())
	{
		cerr << "Could not open " << path << "\n";
		return false;
	}
	
	unsigned* header = new unsigned[4];
	file.read((char*)header, sizeof(unsigned)* 4);

	alphabet.clear();
	ngrams.clear();
	level = header[2];
	alphabetCount = header[3];

	ElemType tempelem;
	unsigned tempunsigned;

	//alphabet
	for (unsigned i = 0; i < header[0]; ++i)
	{
		file.read((char*)&tempelem, sizeof(ElemType));
		file.read((char*)&tempunsigned, sizeof(unsigned));

		alphabet.insert(make_pair(tempelem, tempunsigned));
	}

	//ngrams
	for (unsigned i = 0; i < header[1]; ++i)
	{
		ElementList<ElemType> tempelemlist;
		NGramSubcontainer<ElemType> tempngramsubcontainer;

		//elemlist
		unsigned elemlistsize;
		file.read((char*)&elemlistsize, sizeof(unsigned));
		tempelemlist.list.reserve(elemlistsize);
		for (unsigned i = 0; i < elemlistsize; ++i)
		{
			file.read((char*)&tempelem, sizeof(ElemType));
			tempelemlist.list.push_back(tempelem);
		}
		//ngramsubcontainer
			file.read((char*)&tempngramsubcontainer.totalProbability, sizeof(unsigned));
		//elements
		unsigned elementssize;
		file.read((char*)&elementssize, sizeof(unsigned));
		for (unsigned i = 0; i < elementssize; ++i)
		{
			file.read((char*)&tempelem, sizeof(ElemType));
			file.read((char*)&tempunsigned, sizeof(unsigned));
			tempngramsubcontainer.elements.insert(make_pair(tempelem, tempunsigned));
		}
		ngrams.list.insert(make_pair(tempelemlist, tempngramsubcontainer));
	}
	file.close();
	loaded = true;
	return true;
}











bool LoadFile(const char* path, char*& buffer)
{
	using namespace std;
	fstream file(path, ios::in | ios::binary | ios::ate);
	if (file.fail())
	{
		cerr << "Error opening " << path << "\n";
		return false;
	}
	unsigned size = (unsigned)file.tellg();
	file.seekg(0);
	buffer = new char[size];
	*(buffer + (size - 1)) = '\0';
	file.read(buffer, size);
	file.close();
	return true;
}

void ToLower(char* text)
{
	while (*text != '\0')
	{
		*text = tolower(*text);
		++text;
	}
}

void SortVovelConsonants(char* str, std::string& vovels, std::string& consonants, std::string& frequency)
{
	using namespace std;

	while (*str != '\0')
	{
		char c = *str;
		if (isalpha(c))
		{
			if (c == 'a' || c == 'o' || c == 'u' || c == 'e' || c == 'i' || c == 'y')
			{
				frequency.push_back(48);
				vovels.push_back(c);
			}
			else
			{
				frequency.push_back(49);
				consonants.push_back(c);
			}
		}
		++str;
	}
}



/*
int main()
{
using namespace std;

MarkovGenerator<char> generator;

char* buffer=nullptr;
//buffer = "THIS is an edseoipfesfgsgzerhbxf thzre ghdz reg dr g\d serg shnseifsegfkuryns r5ghsb r5y nu6 sm5hrbgfya4 emnrhxfgv ys 4mentjrbhxdgv xzrmjnhvy srtvh zrdmng e zserg zrdbdy hgdrg wes fghwa  azsmtgb rfdbhrthzrjnc fzrtujh drhsefygaself2";
LoadFile("EnglishSample.txt", buffer);
ToLower(buffer);


generator.processStr(buffer, 5, [] (const char& c) ->bool {return (c>-1&&c<256&&isalpha(c));});

generator.save("uber.freq");

MarkovGenerator<char> generatorloaded;

generatorloaded.load("uber.freq");

delete[] buffer;

cout << "Running...";

unsigned generateCount = 5000;

ElementList<char> freuqencyrecord;
string output;
output.reserve(generateCount);

for (unsigned i = 0; i < generateCount; ++i)
{
	char c = generatorloaded.nextElement(freuqencyrecord);
output.push_back(c);
freuqencyrecord.list.push_back(c);


std::cout << output.back();
}

fstream outfile("out.txt", ios::out | ios::trunc);

outfile << output.c_str();

cin.get();
}
*/



int main()
{
	using namespace std;

	MarkovGenerator<char> vovelgenerator;
	MarkovGenerator<char> consonantgenerator;
	MarkovGenerator<char> frequencygenerator;
	

	char* buffer=nullptr;
	LoadFile("EnglishSample.txt", buffer);
	ToLower(buffer);

	string vovelconsonantfrequency, vovels, consonants;
	SortVovelConsonants(buffer, vovels, consonants, vovelconsonantfrequency); //48=vovel,49=consonant

	vovelgenerator.processStr(vovels, 7);
	consonantgenerator.processStr(consonants, 3);
	frequencygenerator.processStr(vovelconsonantfrequency, 3);

	vovelgenerator.save("vovelfrequencies.freq");
	consonantgenerator.save("consonantfrequencies.freq");
	frequencygenerator.save("vovelconsonantfrequencies.freq");

	MarkovGenerator<char> vovelloaded, consonantloaded, frequencyloaded;
	vovelloaded.load("vovelfrequencies.freq");
	consonantloaded.load("consonantfrequencies.freq");
	frequencyloaded.load("vovelconsonantfrequencies.freq");

	//delete[] buffer;
	cout << "Running...";

	unsigned generateCount = 5000;

	ElementList<char> freuqencyrecord, vovelrecord, consonantrecord;
	string output;
	output.reserve(generateCount);

	for (unsigned i = 0; i < generateCount; ++i)
	{
		char vovelorconsonant = frequencyloaded.nextElement(freuqencyrecord);
		freuqencyrecord.list.push_back(vovelorconsonant);

		if (vovelorconsonant == 48)
		{
			char vovel = vovelloaded.nextElement(vovelrecord);
			output.push_back(vovel);
			vovelrecord.list.push_back(vovel);
		}
		else
		{
			char consonant = consonantloaded.nextElement(consonantrecord);
			output.push_back(consonant);
			consonantrecord.list.push_back(consonant);
		}

		std::cout << output.back();
	}

	fstream outfile("out.txt", ios::out | ios::trunc);
	
	outfile << output.c_str();

	cin.get();
}