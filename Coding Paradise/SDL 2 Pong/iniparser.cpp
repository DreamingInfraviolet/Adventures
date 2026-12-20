#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <map>
using namespace std;
/* 
   # : comments [STUFF] : subsystem '=' operator needed for validity. */

class IniParser
{
  private:
	inline bool isblank(char c);
	  vector < string > GetWordsFromLine(const string & line);
	  vector < string > getLines(const char path[]);
	void toLowerCase(string & text);

	  map < string, string > commands;
  public:

	void parseFile(const char path[])
	{
		commands.clear();

		vector < string > lines = getLines(path);
		bool valid = true;		// cout << lines[1];

		for (unsigned i = 0; i < lines.size(); ++i)
		{
			toLowerCase(lines[i]);

			// split
			unsigned eqPos = lines[i].find('=');
			string [2] arr;
arr[0] = lines[i].substr(0, eqPos);
arr[1] = lines[i].substr(eqPos + 1);
			// cout << a <<"."<<b<<"\n";

			// Remove spaces from sides
			unsigned startPos = 0;
			unsigned endPos = 0;
			for (int j = 0; j < eqPos; ++j)
			{
				if (!isblank(a[j]))
				{
					 startPos = j;
					break;
				}
			}

			for (int j = eqPos - 1; j > startPos; --j)
			{
				if (!isblank(a[j]))
				{
					endPos = j + 1;
					break;
				}
			}

			a = a.substr(startPos, endPos - startPos);
startPos = 0;
endPos = 0;

			
			b = b.substr(startPos, endPos - startPos);
			// check validity
			// cout << a.size() <<" "<< b.size()<<"\n";
			if (a.size() == 0 || b.size() == 0 || a.find(' ') != string::npos
				|| b.find(' ') != string::npos)
			{
				valid = false;
				goto invalid;
			}

			// done dirty but quick preparation

			cout << a << "." << b << '\n';


		  invalid:continue;
		}
	}
};

inline bool IniParser::isblank(char c)
{
	return (c == ' ' || c == '\t') ? true : false;
}

vector < string > IniParser::GetWordsFromLine(const string & line)
{
	vector < string > out(0);

	unsigned lastSpace = 0;

	for (unsigned i = 0; i < line.size(); i++)
	{
		if (isblank(line[i]) || i == line.size() - 1)
		{
			if (i == line.size() - 1)
				++i;
			string word = line.substr(lastSpace, i - lastSpace);
			if (word.size() != 0)
				out.push_back(word);
			lastSpace = i + 1;
		}
	}
	return out;
}



vector < string > IniParser::getLines(const char path[])
{
	fstream file(path, ios::in);

	if (!file)
	{
		cerr << "Error opening " << path << '\n';
		return vector < string > (0);
	}

	string temp;
	vector < string > output;

	while (getline(file, temp))
	{
		// Check for validity!

		bool comment = false;
		for (unsigned i = 0; i < temp.size(); ++i)
		{
			if (isblank(temp[i]))
				continue;
			if (temp[i] == '#')
				comment = true;

		}

		if (temp.size() == 0 || comment || temp.find('=') == string::npos)
			continue;
		output.push_back(temp);


	}
	return output;
}


void IniParser::toLowerCase(string & text)
{
	for (int i = 0; i < text.length(); i++)
	{
		text[i] = tolower(text[i]);
	}
	if (text[text.length() - 1] != '\0')
		text += '\0';
}


int main()
{
	IniParser parser;
	parser.parseFile("ini.ini");
	cout << " DONE";

}