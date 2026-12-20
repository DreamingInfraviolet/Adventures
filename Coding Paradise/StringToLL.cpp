#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include "miscFunctionsDrak.h"

using namespace std;


class NumericalEncoder
{
  private:

	template < class t > void setBit(t & number, int pos, bool value);

	string findInvalidCharacters(string text);

  public:
	  std::vector < unsigned long long >code;

	  NumericalEncoder()
	{
	}
	NumericalEncoder(string & text)
	{
		encode(text);
	}
	void encode(string & text);
	string decode();
};









int main()
{
	string text = "Hello world! :)\n";

	NumericalEncoder code(text);


	cout << "\n" << code.decode();
}




string NumericalEncoder::findInvalidCharacters(string text)
{
	string output;

	for (int j = 0; j < text.size(); j++)
	{
		if (((int)text[j] > 31 && (int)text[j] < 159) || text[j] == '\n')
			continue;

		cout << "Invalid character " << (int)text[j] << "\n";
		output += text[j];
	}
	return output;
}


template < class t >
	void NumericalEncoder::setBit(t & number, int pos, bool value)
{
	t changer = 1;
	changer = changer << (pos);
	if (value)
	{
		number = number | changer;
	}

	else
	{
		number = number & ~changer;
	}
}


void NumericalEncoder::encode(string & text)
{
	string invalid = findInvalidCharacters(text);
	eraseChars(text, false, invalid);

	code.clear();
	unsigned vectorPos = 0;
	code.push_back(0ull);

	for (int i = 0; i < text.size(); i++)
	{

		if ((i % 9 == 0) && (i != 0))
		{
			vectorPos++;
			code.push_back(0ull);
		}


		unsigned short charcode;

		switch (text[i])
		{
		case ' ':
			charcode = 0;
			break;
		default:
			charcode = (unsigned short)(text[i]) - 31;
		}

cout << charcode+31 << " ";

cout << "\n"<<i*8-vectorPos*sizeof(code[vectorPos])*8-vectorPos*(-1)<<"\n\n";

		for (int j = i*7-vectorPos*sizeof(code[vectorPos])*8-vectorPos*(-1); j < i*7-vectorPos*sizeof(code[vectorPos])*8-vectorPos*(-1)+8; j++)
		{
			setBit(code[vectorPos],
				   j - sizeof(code[vectorPos]) * 8 * vectorPos,
				   charcode >> (j - i * 7) & 1);
		}
	}

}


string NumericalEncoder::decode()
{
	string retrieved;

	for (int x = 0; x < code.size(); x++)
	{
		for (int i = 0; i < 9; i++)
		{
			unsigned short block = 0;

			for (int j = 0; j < 7; j++)
				setBit(block, j, code[x] >> (j + i * 7) & 1);

			switch (block)
			{
			case 0:
				retrieved[i] += ' ';
				break;
			default:
				retrieved[i] += (char)(block + 31);
			}

			cout << retrieved[i] << " ";
		}
	}

	return retrieved;
}