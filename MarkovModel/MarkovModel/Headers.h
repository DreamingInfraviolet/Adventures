#ifndef HEADERS_H
#define HEADERS_H

template <class ElemType> class Iter
{
public:
    typename std::map<ElemType,unsigned>::iterator iter;
};

template < class ElemType > class ElementList
{
private:

public:
    std::vector < ElemType > list;

    void clear();
    void add (ElemType& elem);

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
    unsigned elemSize;

public:
    ElementList < ElemType > data;
    std::map < ElemType, unsigned > alphabet;
    NGramContainer < ElemType > ngrams;
    ElemType probabilitySelect (Iter<ElemType>* it1, Iter<ElemType>* it2, unsigned total);
    Iter<ElemType> tempIt1, tempIt2;

    unsigned getAlphabetCount(std::map < ElemType,unsigned >* alphabet);

    MarkovGenerator();

    bool process(const char path[], unsigned level = 1, bool AcceptElem (const ElemType&) = nullptr,unsigned startOffset=0,
                 long elemCount=-1, bool clean_ =false);
bool processStr(const std::string& str, unsigned level, bool AcceptElem (const ElemType&) = nullptr, bool clean_ = false);

    ElemType nextElement();
    ElemType nextElement(ElementList<ElemType>& lastString);
    void clear();	 // Clears all
    void clean();	 // Just erases optional stuff

    bool ReadInput(const char path[], ElementList < ElemType > *data, bool AcceptElem (const ElemType& ) =[](ElemType& elem){return true;}, unsigned startOffset = 0, long elemCount = -1);
    void CreateAlphabet(const ElementList < ElemType > *data, std::map < ElemType, unsigned >*alphabet, bool AcceptElem (const ElemType& ) =[](ElemType& elem){return true;});

    void CreateNGrams(const ElementList < ElemType > *data,NGramContainer < ElemType > *ngrams, unsigned depth);

    void setLevel (unsigned level);
};

#endif // HEADERS_H
