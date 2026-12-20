#ifndef HEADERS_H
#define HEADERS_H

template <class ElemType> class Iter
{
public:
	typename std::map<ElemType, unsigned>::iterator iter;
};

template < class ElemType > class ElementList
{
private:

public:
	std::vector < ElemType > list;

	void clear();
	void add(ElemType& elem);

	std::pair < ElementList<ElemType>, ElemType > split();
	ElementList<ElemType> sublistLen(unsigned pos, unsigned len) const;
	ElementList<ElemType> lastChars(unsigned count);

	bool operator < (const ElementList<ElemType>& elem) const;
	bool operator > (const ElementList<ElemType>& elem) const;
};

template < class ElemType > class NGramSubcontainer
{
public:
	unsigned totalProbability;
	std::map < ElemType, unsigned >elements;
	NGramSubcontainer();
	NGramSubcontainer(const ElemType *);
	void insert(const ElemType * e);
};


template < class ElemType > class NGramContainer
{
public:

	std::map < ElementList<ElemType>, NGramSubcontainer<ElemType>> list;

	~NGramContainer();
	void insert(const std::pair < ElementList<ElemType>, ElemType >&);
	void clear();
};




template < class ElemType > class MarkovGenerator
{
private:
	bool loaded = false;
	unsigned level = 1;
	unsigned alphabetCount = 0;

public:
	ElementList < ElemType > data;

	//
	std::map < ElemType, unsigned > alphabet;
	NGramContainer < ElemType > ngrams;
	
	//

	Iter<ElemType> tempIt1, tempIt2;

	ElemType probabilitySelect(Iter<ElemType>* it1, Iter<ElemType>* it2, unsigned total);

	unsigned getAlphabetCount(std::map < ElemType, unsigned >* alphabet);

	MarkovGenerator();

	bool process(const char path[], unsigned level = 1, bool AcceptElem(const ElemType&) = nullptr, unsigned startOffset = 0,
		long elemCount = -1, bool clean_ = false);
	bool processStr(const std::string& str, unsigned level, bool AcceptElem(const ElemType&) = nullptr, bool clean_ = true);

	ElemType nextElement();
	ElemType nextElement(ElementList<ElemType>& lastString);
	void clear();	 // Clears all
	void clean();	 // Just erases optional stuff

	bool ReadInput(const char path[], ElementList < ElemType > *data, bool AcceptElem(const ElemType&) = [](ElemType& elem){return true; }, unsigned startOffset = 0, long elemCount = -1);
	void CreateAlphabet(const ElementList < ElemType > *data, std::map < ElemType, unsigned >*alphabet, bool AcceptElem(const ElemType&) = [](ElemType& elem){return true; });

	void CreateNGrams(const ElementList < ElemType > *data, NGramContainer < ElemType > *ngrams, unsigned depth);

	void setLevel(unsigned level);

	bool save(const char* path);
	bool load(const char* path);
};


/*
File format:
uint - alphabet size
uint - ngrams
uint - ngram level
uint alphabetcount
//alphabet
[
ElemType
unsigned
]
//ngrams
[
//elementlist
[
//first
uint size
[
ElemType elements
]
//second
uint totalprobability
uint size
[
elemtype
unsigned
]
]
]
*/



#endif // HEADERS_H




/*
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
*/