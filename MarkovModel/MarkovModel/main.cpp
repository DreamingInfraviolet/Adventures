#include <algorithm>
#include <thread>
#include <vector>
#include <iostream>
#include <fstream>
#include <map>
#include <random>
#include <chrono>

#include "Headers.h"

#define DEBUG_

template <class ElemType> std::pair < ElementList<ElemType>, ElemType > ElementList<ElemType>::split()
{
    std::pair < ElementList, ElemType > out;
    out.first.list = list;
    out.second = list[list.size() - 1];
    out.first.list.pop_back();
    return out;
}
template <class ElemType> ElementList<ElemType> ElementList<ElemType>::sublistLen(unsigned pos, unsigned len) const
{
    ElementList out;
    out.list.reserve(len);
    for (unsigned i = pos, j = 0; j < len; ++i, ++j) // && i < list.size()
        out.list.push_back (list[i]);
    return out;
}

template <class ElemType> ElementList<ElemType> ElementList<ElemType>::lastChars (unsigned count)
{
    return sublistLen (list.size()-count, count);
}


template <class ElemType> bool ElementList<ElemType>::operator < (const ElementList<ElemType>& elem) const
{

#ifdef DEBUG_
    if (list.size() != elem.list.size()) std::cerr <<"MG: "<<__FILE__<<": "<<__LINE__<<" Mismatching size! "<< list.size()<<" "<<elem.list.size()<<"\n";
#endif
    int comparison = 0;
    for (unsigned i = 0; i < list.size(); ++i)
        comparison += (list[i]<elem.list[i]) ? -1:1;
    return (comparison < 0);
}

template <class ElemType> bool ElementList<ElemType>::operator > (const ElementList<ElemType>& elem) const
{
    int comparison = 0;
#ifdef DEBUG_
    if (list.size() != elem.list.size()) std::cerr <<"MG: "<< __FILE__<<": "<<__LINE__<<" Mismatching size!\n";
#endif
    for (unsigned i = 0; i < list.size(); ++i)
        comparison += (list[i]<elem.list[i]) ? -1:1;
    return (comparison > 0);
}



template<class ElemType> NGramSubcontainer<ElemType>::NGramSubcontainer()
{totalProbability = 0;}
template<class ElemType> NGramSubcontainer<ElemType>::NGramSubcontainer(const ElemType *e)
{elements[*e] = 1;}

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
    uniform_int_distribution<unsigned> dist (min, max);
    generator.seed (chrono::system_clock::now().time_since_epoch().count());
    return dist(generator);
}





template <class ElemType> MarkovGenerator<ElemType>::MarkovGenerator()
{
    elemSize=sizeof(ElemType);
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

template <class ElemType> ElemType MarkovGenerator<ElemType>::probabilitySelect (Iter<ElemType> *it1,
                                                                                 Iter<ElemType> *it2, unsigned total)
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
    tempIt1.iter = alphabet.end();

    return probabilitySelect (&tempIt1, &tempIt1, alphabetCount);
}

template <class ElemType> ElemType MarkovGenerator<ElemType>::nextElement(ElementList<ElemType>& lastString)
{
    if (level>lastString.list.size())
        return nextElement();

    ElementList<ElemType> ending = lastString.lastChars(level);
    typename std::map < ElementList<ElemType>, NGramSubcontainer<ElemType>>::iterator it = ngrams.list.find(ending);
    if (it == ngrams.list.end())
    {
        return nextElement();
    }
    else
    {
        tempIt1.iter = it->second.elements.begin();
        tempIt2.iter = it->second.elements.end();
        return probabilitySelect (&tempIt1, &tempIt2, it->second.totalProbability);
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
    unsigned lim = data->list.size()-level+1;
    for (unsigned i = 0; i < lim; ++i)
    {
        ngrams->insert(data->sublistLen (i,level).split());
    }
}

template <class ElemType> void MarkovGenerator<ElemType>::CreateAlphabet(const ElementList<ElemType> * data, std::map < ElemType, unsigned >*alphabet, bool AcceptElem (const ElemType&))
{
    using namespace std;

    for (unsigned i = 0; i < data->list.size(); ++i)
    {
        if (AcceptElem!=nullptr && !AcceptElem ((data->list)[i])) continue;
        auto elemLocation = alphabet->find((data->list)[i]);
        if (elemLocation == alphabet->end())
            (*alphabet)[(data->list)[i]] = 1;
        else
            ++(elemLocation->second);
    }
}

template <class ElemType> bool MarkovGenerator<ElemType>::ReadInput(const char path[], ElementList < ElemType > *data,bool AcceptElem (const ElemType&),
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
    toRead -= toRead % elemSize + startOffset;
    elemCount = toRead / sizeof(ElemType);

    ElemType* buffer = new char [toRead];

    file.seekg(startOffset);
    file.read((char*)buffer, toRead);

    if (AcceptElem!=nullptr)
        for (unsigned i = 0; i < toRead; i+=sizeof(ElemType))
        {
            if (AcceptElem(buffer[i])) data->list.push_back(buffer[i]);
        }
    else
        for (unsigned i = 0; i < toRead; i+=sizeof(ElemType))
        {
            data->list.push_back(buffer[i]);
        }

    delete[] buffer;

    return true;
}


template <class ElemType> bool MarkovGenerator<ElemType>::process(const char path[], unsigned level, bool AcceptElem ( const ElemType&),
                                                                  unsigned startOffset, long elemCount, bool clean_)
{
    clear();
    setLevel(level);

    if (!ReadInput(path, &data, AcceptElem, startOffset, elemCount)) return false;
    if (data.list.size() < level)
    {
        std::cerr<<"MG: Level bigger than input size. Aborting...\n";
        return false;
    }
    CreateAlphabet(&data, &alphabet, AcceptElem);
    CreateNGrams(&data, &ngrams, level);

    if (clean_)
        clean();

    return true;
}

template <class ElemType> bool MarkovGenerator<ElemType>::processStr(const std::string& str, unsigned level, bool AcceptElem (const ElemType&), bool clean_)
{
    clear();
    setLevel (level);

    unsigned toRead = str.size() - str.size() % elemSize;
    unsigned elemCount = toRead / sizeof(ElemType);

    if (elemCount < level)
    {
        std::cerr<<"MG: Level bigger than input size. Aborting...\n";
        return false;
    }

    if (AcceptElem!=nullptr)
        for (unsigned i = 0; i < elemCount; ++i)
            if (AcceptElem (*(ElemType*)&str[i*sizeof(ElemType)])) data.list.push_back(*(ElemType*)&str[i*sizeof(ElemType)]);

    else
        for (unsigned i = 0; i < elemCount; ++i)
            data.list.push_back(*(ElemType*)&str[i*sizeof(ElemType)]);


    CreateAlphabet(&data, &alphabet, AcceptElem);
    CreateNGrams(&data, &ngrams, level);

    if (clean_)
        clean();

    return true;
}

template <class ElemType> void MarkovGenerator<ElemType>::setLevel(unsigned l)
{
    level = (l<3) ? 2:l;
}

int main ()
{
    using namespace std;

    MarkovGenerator<char> generator;
    ElementList<char> ls;
    generator.processStr ("This is a very weird experiment", 2);

    cout << "Running...";

    for (int i = 0; i < 100; ++i)
    {
        char c = (generator.nextElement(ls));
        ls.list.push_back(c);

        std::cout<<ls.list[ls.list.size()-1];
    }

}
