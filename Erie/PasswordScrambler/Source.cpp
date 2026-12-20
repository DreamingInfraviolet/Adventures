#include "stdafx.h"
#include <cstring>
#include "vovelconsonantfrequencies.h"
#include "vovelfrequencies.h"
#include "consonantfrequencies.h"

//#define DEBUG_

void Error(std::string err)
{
	wxMessageBox(err, "Error", wxOK | wxICON_ERROR);
}


class MTwister
{
private:
	unsigned seed;
	std::mt19937_64 generator;
public:
	MTwister()
	{
		setSeed(0);
	}
	void setSeed(long seed_)
	{
		seed = seed_;
		generator.seed(seed);
	}
	long long next(long min, long max)
	{
		using namespace std;
		uniform_int_distribution < long long >dist(min, max);
		return dist(generator);
	}

	unsigned oneAtATime(const char *key, unsigned len, unsigned seed) const
	{
		unsigned hash = len + seed;
		while (len--)
		{
			hash += (*key++);
			hash += (hash << 10);
			hash ^= (hash >> 6);
		}
		hash += (hash << 3);
		hash ^= (hash >> 11);
		hash += (hash << 15);
		return (hash);
	}

};

template < class ElemType > std::pair < ElementList < ElemType >,
	ElemType > ElementList < ElemType >::split()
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

template < class ElemType > ElementList < ElemType > ElementList <
	ElemType >::sublistLen(unsigned pos, unsigned len)
	const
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

		for (unsigned i = pos, j = 0; j < len; ++i, ++j)	// && i <
			// list.size()
			out.list.push_back(list[i]);
		return out;
	}

template < class ElemType > ElementList < ElemType > ElementList <
	ElemType >::lastChars(unsigned count)
{
		return sublistLen(list.size() - count, count);
	}

template < class ElemType > void ElementList <ElemType >::clear()
{
	list.clear();
}

template < class ElemType > bool ElementList <
	ElemType >::operator <(const ElementList < ElemType > &elem)
	const
{

#ifdef DEBUG_
		if (list.size() != elem.list.size())
			std::cerr << "MG: " << " Mismatching size! " << list.
			size() << " " << elem.list.size() << "\n";
#endif
		int comparison = 0;
		for (unsigned i = 0; i < list.size(); ++i)
			comparison += (list[i] < elem.list[i]) ? -1 : 1;
		return (comparison < 0);
	}
template < class ElemType > bool ElementList <
	ElemType >::operator >(const ElementList < ElemType > &elem)
	const
{
		int comparison = 0;
#ifdef DEBUG_
		if (list.size() != elem.list.size())
			std::
			cerr << "MG: " << __FILE__ << ": " << __LINE__ <<
			" Mismatching size!\n";
#endif
		for (unsigned i = 0; i < list.size(); ++i)
			comparison += (list[i] < elem.list[i]) ? -1 : 1;
		return (comparison > 0);
	}

template < class ElemType > NGramSubcontainer < ElemType >::NGramSubcontainer()
{
	totalProbability = 0;
}

template < class ElemType > NGramSubcontainer <
	ElemType >::NGramSubcontainer(const ElemType * e)
{
		totalProbability = 0;
		elements[*e] = 1;
	}

template < class ElemType > void NGramSubcontainer <
	ElemType >::insert(const ElemType * e)
{
		auto pos = elements.find(*e);
		if (pos == elements.end())
			elements[*e] = 1;
		else
			++(pos->second);
		++totalProbability;
	}

template < class ElemType > NGramContainer < ElemType >::~NGramContainer()
{
	clear();
}

template < class ElemType > void NGramContainer < ElemType >::clear()
{
	list.clear();
}

template < class ElemType > void NGramContainer <
	ElemType >::insert(const std::pair < ElementList < ElemType >,
	ElemType > &in)
{
		auto it = list.find(in.first);
		if (it == list.end())
			list[in.first] = NGramSubcontainer < ElemType >(&in.second);
		else
			it->second.insert(&in.second);
	}

template < class ElemType > MarkovGenerator < ElemType >::MarkovGenerator()
{
}

template < class ElemType > unsigned MarkovGenerator <
	ElemType >::getAlphabetCount(std::map < ElemType, unsigned >*alphabet)
{
		unsigned count = 0;
		for (auto it = alphabet->begin(); it != alphabet->end(); ++it)
		{
			count += it->second;
		}
		return count;
	}

template < class ElemType > ElemType MarkovGenerator < ElemType >::probabilitySelect(Iter < ElemType > *it1, Iter < ElemType > *it2, unsigned total)
{
	unsigned randNum;
	if (total > 0)
		randNum = twister->next(1, total);
	else
		randNum = 0;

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

template < class ElemType > ElemType MarkovGenerator <
	ElemType >::nextElement()
{
		tempIt1.iter = alphabet.begin();
		tempIt2.iter = alphabet.end();

		return probabilitySelect(&tempIt1, &tempIt2, alphabetCount);
	}

template < class ElemType > ElemType MarkovGenerator <
	ElemType >::nextElement(ElementList < ElemType > &lastString)
{
		if (level > lastString.list.size())
			return nextElement();

		ElementList < ElemType > ending = lastString.lastChars(level - 1);
		typename std::map < ElementList < ElemType >,
			NGramSubcontainer < ElemType >> ::iterator it =
			ngrams.list.find(ending);
		if (it == ngrams.list.end())
		{
			return nextElement();
		}
		else
		{
			tempIt1.iter = it->second.elements.begin();
			tempIt2.iter = it->second.elements.end();
			return probabilitySelect(&tempIt1, &tempIt2,
				it->second.totalProbability);
		}
	}

template < class ElemType > void MarkovGenerator < ElemType >::clear()
{
	alphabet.clear();
	ngrams.clear();
}

template < class ElemType > void MarkovGenerator <
	ElemType >::setLevel(unsigned l)
{
		level = (l < 3) ? 2 : l;
	}

class BufferObject
{
	char * buffer;
	unsigned index;
	unsigned size;
public:

	BufferObject()
	{
		buffer = nullptr;
		index = 0;
		size = 0;
	}

	BufferObject(char* buffer_, unsigned size_)
	{
		buffer = buffer_;
		size = size_;
		index = 0;
	}

	void read(char* out, unsigned len)
	{
		memcpy(out, buffer + index, len);
		index += len;


	}
	void seekg(unsigned pos)
	{
		index = pos;
	}
	unsigned tellg()
	{
		return index;
	}
};



template < class ElemType > bool MarkovGenerator <
	ElemType >::load(BufferObject file)
{
		using namespace std;

		unsigned header [4];
		file.read((char *)header, sizeof(unsigned)* 4);

		alphabet.clear();
		ngrams.clear();
		setLevel(header[2]);
		alphabetCount = header[3];

		ElemType tempelem;
		unsigned tempunsigned;

		// alphabet
		for (unsigned i = 0; i < header[0]; ++i)
		{
			file.read((char *)&tempelem, sizeof(ElemType));
			file.read((char *)&tempunsigned, sizeof(unsigned));

			alphabet.insert(make_pair(tempelem, tempunsigned));
		}

		// ngrams
		for (unsigned i = 0; i < header[1]; ++i)
		{
			ElementList < ElemType > tempelemlist;
			NGramSubcontainer < ElemType > tempngramsubcontainer;

			// elemlist
			unsigned elemlistsize;
			file.read((char *)&elemlistsize, sizeof(unsigned));
			tempelemlist.list.reserve(elemlistsize);
			for (unsigned i = 0; i < elemlistsize; ++i)
			{
				file.read((char *)&tempelem, sizeof(ElemType));
				tempelemlist.list.push_back(tempelem);
			}
			// ngramsubcontainer
			file.read((char *)&tempngramsubcontainer.totalProbability,
				sizeof(unsigned));
			// elements
			unsigned elementssize;
			file.read((char *)&elementssize, sizeof(unsigned));
			for (unsigned i = 0; i < elementssize; ++i)
			{
				file.read((char *)&tempelem, sizeof(ElemType));
				file.read((char *)&tempunsigned, sizeof(unsigned));
				tempngramsubcontainer.elements.
					insert(make_pair(tempelem, tempunsigned));
			}
			ngrams.list.insert(make_pair(tempelemlist, tempngramsubcontainer));
		}
		loaded = true;
		return true;
	}

MarkovGenerator < char >vovelloaded, consonantloaded, frequencyloaded;
char NextLetter(MarkovGenerator < char >&vovelloaded,
	MarkovGenerator < char >&consonantloaded,
	MarkovGenerator < char >&frequencyloaded,
	ElementList < char >&freuqencyrecord,
	ElementList < char >&vovelrecord,
	ElementList < char >&consonantrecord)
{
	char vovelorconsonant = frequencyloaded.nextElement(freuqencyrecord);
	freuqencyrecord.list.push_back(vovelorconsonant);

	char c;

	if (vovelorconsonant == 48)
	{
		c = vovelloaded.nextElement(vovelrecord);
		vovelrecord.list.push_back(c);
	}
	else
	{
		c = consonantloaded.nextElement(consonantrecord);
		consonantrecord.list.push_back(c);
	}
	return c;
}

#define GENERATORARGS vovelloaded, consonantloaded, frequencyloaded, freuqencyrecord, vovelrecord, consonantrecord

std::string ToString(long num)
{
	std::stringstream stream;
	stream << num;
	return stream.str();
}








//////////////////////
enum IDS { PASSWORDIN_ID, NAMEIN_ID, PASSWORDOUT_ID, GENERATEBUTTON_ID };
class MainWindow :public wxFrame
{
public:
	wxTextCtrl* passwordIn;
	wxTextCtrl* nameIn;
	wxTextCtrl* passwordOut;
	wxButton* generateButton;

	std::vector < char >symbols;

	MarkovGenerator < char >vovelloaded, consonantloaded, frequencyloaded;
	MTwister twister;

	void generate(wxCommandEvent& event)
	{
		using namespace std;
		
		string passtext, nametext;
		passtext = passwordIn->GetLineText(0);
		nametext = nameIn->GetLineText(0);

		////////

		string generatedtext;
		ElementList < char >freuqencyrecord, vovelrecord, consonantrecord;

		// //////////////

		string combinedstringseed =
			ToString(twister.
			oneAtATime((const char *)passtext.c_str(),
			passtext.size(), 894971)) +
			ToString(twister.
			oneAtATime((const char *)nametext.c_str(),
			nametext.size(), 8541));

		unsigned seed = twister.oneAtATime(combinedstringseed.c_str(), combinedstringseed.size(), 143);
		twister.setSeed((seed == 0) ? 1 : seed);	// init state for current password

		// //////////

		bool numberused = false, symbolused = false;
		unsigned size = twister.next(13, 15);
		unsigned letterlimit = size - twister.next(2, 5);
		unsigned forcecapitalpos = twister.next(1, letterlimit - 1);
		for (unsigned i = 0; i < letterlimit; ++i)
		{
			char c = NextLetter(GENERATORARGS);

			if (i == forcecapitalpos)
			{
				generatedtext.push_back(toupper(c));
				continue;
			}

			switch (c)
			{
			case 'a':
				if (twister.next(0, 3) != 0)
				{
					symbolused = true;
					c = '@';
				}
				break;
			case 's':
				if (twister.next(0, 4) != 0)
				{
					symbolused = true;
					c = '$';
				}
				break;
			}
			if (twister.next(0, 16) == 0)
			{
				generatedtext.
					push_back(symbols[twister.next(0, symbols.size() - 1)]);
				if (generatedtext.back()<10)
					numberused = true;
				else
					symbolused = true;
				++i;
			}

			if (twister.next(0, 4) == 0)
				c = toupper(c);
			generatedtext.push_back(c);
		}

		unsigned backoffset = 0;
		if (twister.next(0, 1) == 0)
		{
			if (!numberused)
			{
				generatedtext.push_back(symbols[twister.next(0, 9)]);
				backoffset++;
			}
			if (!symbolused)
			{
				generatedtext.push_back(symbols[twister.next(10, symbols.size())]);
				backoffset++;
			}
		}
		else
		{
			if (!symbolused)
			{
				generatedtext.push_back(symbols[twister.next(10, symbols.size())]);
				backoffset++;
			}
			if (!numberused)
			{
				generatedtext.push_back(symbols[twister.next(0, 9)]);
				backoffset++;
			}
		}
		unsigned remaining = size - generatedtext.size() - backoffset;
		for (unsigned i = 0; i < remaining; ++i)
		{
			generatedtext.
				push_back(symbols[twister.next(0, symbols.size() - 1)]);
		}
		// //////////////

		passwordOut->Clear();
		passwordOut->AppendText(generatedtext);
	}



	MainWindow(const std::string& title, int width, int height) :wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(width, height), wxMINIMIZE_BOX| wxMAXIMIZE_BOX | wxSYSTEM_MENU | wxCAPTION | wxCLOSE_BOX)
	{
		symbols = symbols = { '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '@', '$', '#' };

		vovelloaded.twister = &twister;
		consonantloaded.twister = &twister;
		frequencyloaded.twister = &twister;

		vovelloaded.load(BufferObject(vovelfreqdata, vovelfreqdata_len));
		consonantloaded.load(BufferObject(consonantfreqdata, consonantfreqdata_len));
		frequencyloaded.load(BufferObject(vovelconsonantfreq, vovelconsonantfreq_len));



		passwordIn = new wxTextCtrl(this, PASSWORDIN_ID, "", wxDefaultPosition, wxSize(300, 20), wxTE_NO_VSCROLL | wxTE_PASSWORD);
		nameIn = new wxTextCtrl(this, NAMEIN_ID, "", wxDefaultPosition, wxSize(300, 20), wxTE_NO_VSCROLL);
		passwordOut = new wxTextCtrl(this, PASSWORDOUT_ID, "", wxDefaultPosition, wxSize(300, 20), wxTE_NO_VSCROLL | wxTE_READONLY);
		generateButton = new wxButton(this, GENERATEBUTTON_ID, "Generate", wxDefaultPosition, wxSize(300, 40));

		passwordOut->SetBackgroundColour(wxColour(240, 240, 250));

		wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

		wxStaticText* intro = new wxStaticText(this, -1, "Welcome to Erie, the personalized password generator\nthat promotes website diversity and security.Your Erie\npassword is a unique password that is to be used across\nall your websites in order to generate repeatable results.\nIt will be used to compute individual passwords for\nwebsites given their names.To generate a password,\nplease enter the website name. Spaces are considered\nvalid characters throughout Erie. Erie is case sensitive.", wxDefaultPosition, wxSize(300,140));

		intro->SetBackgroundColour(wxColour(227, 227, 255));
		sizer->Add(intro);
		sizer->Add(new wxStaticLine(this, -1, wxDefaultPosition, wxSize(300, 2), wxVERTICAL));

		wxStaticText* passwordnotif = new wxStaticText(this, -1, "Erie Password:", wxDefaultPosition, wxSize(300, 20));
		passwordnotif->SetBackgroundColour(wxColour(233, 233, 255));
		sizer->Add(passwordnotif);

		sizer->Add(passwordIn);

		sizer->Add(new wxStaticLine(this, -1, wxDefaultPosition, wxSize(300, 2), wxVERTICAL));

		wxStaticText* websitenotif = new wxStaticText(this, -1, "Website name:", wxDefaultPosition, wxSize(300, 20));
		websitenotif->SetBackgroundColour(wxColour(233, 233, 255));
		sizer->Add(websitenotif);

		sizer->Add(nameIn);

		wxStaticText* generatednotif = new wxStaticText(this, -1, "Generated Password:", wxDefaultPosition, wxSize(300, 20));
		generatednotif->SetBackgroundColour(wxColour(233, 233, 255));
		sizer->Add(generatednotif);

		sizer->Add(new wxStaticLine(this, -1, wxDefaultPosition, wxSize(300, 2), wxVERTICAL));

		sizer->Add(passwordOut);
		
		sizer->Add(new wxStaticLine(this, -1, wxDefaultPosition, wxSize(300, 2), wxVERTICAL));

		sizer->Add(generateButton);

		sizer->SetSizeHints(this);
		SetSizer(sizer);

		Centre();
	}

	DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(MainWindow, wxFrame)
EVT_BUTTON(GENERATEBUTTON_ID, MainWindow::generate) // Tell the OS to run MainFrame::OnExit when
END_EVENT_TABLE() // The button is pressed


class Application :public wxApp
{
public:
	virtual bool Application::OnInit() override
	{
		MainWindow* window = new MainWindow("Erie", 700, 900);

		window->Show();
		return true;
	}

};



IMPLEMENT_APP(Application);





//////////////////////

/*
int main()
{
	using namespace std;

	MTwister twister;

	MarkovGenerator < char >vovelloaded, consonantloaded, frequencyloaded;
	vovelloaded.twister = &twister;
	consonantloaded.twister = &twister;
	frequencyloaded.twister = &twister;

	vovelloaded.load("vovelfrequencies.freq");
	consonantloaded.load("consonantfrequencies.freq");
	frequencyloaded.load("vovelconsonantfrequencies.freq");

	unsigned generateCount = 5000;

	string output;

	vector < char >symbols =
	{ '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '@', '$', '#' };

	// //////Done initialising

	using namespace std;

	cout <<
		"Welcome to Erie, the personalized password generator that promotes website diversity and security.\nYour Erie password is a unique password that is to be used across all your websites in order to generate repeatable results.\nIt will be used to compute individual passwords for websites given their names.\nTo generate a password, please enter the website name. \nSpaces are considered valid characters throughout Erie.\nErie is case insensitive.\n\n";
	bool repeat = true;

	while (repeat)
	{
		string seedtext;
		string cintext;
		string generatedtext;
		ElementList < char >freuqencyrecord, vovelrecord, consonantrecord;

		cout << "Erie password: ";
		getline(cin, seedtext);

		cout << "\n\nWebsite Name: ";
		getline(cin, cintext);

		// //////////////

		string combinedstringseed =
			ToString(twister.
			oneAtATime((const char *)seedtext.c_str(),
			seedtext.size(), 894971)) +
			ToString(twister.
			oneAtATime((const char *)cintext.c_str(),
			cintext.size(), 8541));

		unsigned seed = twister.oneAtATime(combinedstringseed.c_str(), combinedstringseed.size(), 143);
		twister.setSeed((seed==0) ? 1:seed);	// init state for current password

		// //////////

		bool numberused = false, symbolused = false;
		unsigned size = twister.next(13, 15);
		unsigned letterlimit = size - twister.next(2, 5);
		unsigned forcecapitalpos = twister.next(1, letterlimit - 1);
		for (unsigned i = 0; i < letterlimit; ++i)
		{
			char c = NextLetter(GENERATORARGS);

			if (i == forcecapitalpos)
			{
				generatedtext.push_back(toupper(c));
				continue;
			}

			switch (c)
			{
			case 'a':
				if (twister.next(0, 3) != 0)
				{
					symbolused = true;
					c = '@';
				}
				break;
			case 's':
				if (twister.next(0, 4) != 0)
				{
					symbolused = true;
					c = '$';
				}
				break;
			}
			if (twister.next(0, 16) == 0)
			{
				generatedtext.
					push_back(symbols[twister.next(0, symbols.size() - 1)]);
				if (generatedtext.back()<10)
					numberused = true;
				else
					symbolused = true;
				++i;
			}

			if (twister.next(0, 4) == 0)
				c = toupper(c);
			generatedtext.push_back(c);
		}

		unsigned backoffset = 0;
		if (twister.next(0, 1) == 0)
		{
			if (!numberused)
			{
				generatedtext.push_back(symbols[twister.next(0, 9)]);
				backoffset++;
			}
			if (!symbolused)
			{
				generatedtext.push_back(symbols[twister.next(10, symbols.size())]);
				backoffset++;
			}
		}
		else
		{
			if (!symbolused)
			{
				generatedtext.push_back(symbols[twister.next(10, symbols.size())]);
				backoffset++;
			}
			if (!numberused)
			{
				generatedtext.push_back(symbols[twister.next(0, 9)]);
				backoffset++;
			}
		}
		unsigned remaining = size - generatedtext.size() - backoffset;
		for (unsigned i = 0; i < remaining; ++i)
		{
			generatedtext.
				push_back(symbols[twister.next(0, symbols.size() - 1)]);
		}
		// //////////////

		cout << "\nYour generated password is: " << generatedtext.c_str();

		while (true)
		{
			cout << "\n\nWould you like to generate another password? (y/n)\n";
			string ans;
			getline(cin, ans);
			if (ans.size() != 1)
				continue;
			ans[0] = tolower(ans[0]);
			if (ans[0] == 'n')
			{
				repeat = false;
				break;
			}
			else if (ans[0] == 'y')
				break;
		}

	}	 // end of repeat loop

	cout << "\n\nThank you for using Erie!\n";

	return 0;

	// //////

	cin.get();
}

*/