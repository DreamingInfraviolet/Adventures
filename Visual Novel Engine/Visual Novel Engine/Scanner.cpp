#include "Scanner.h"
#include "Error.h"


	Scanner::Scanner()
	{
		reset();
	}

	std::string Scanner::substring(unsigned start, unsigned end)
	{
		return str.substr(start, end - start - 1);
	}

	void Scanner::reset()
	{
		index = 0;
		c = SC::UNDEF;
	}
	bool Scanner::load(const char path[])
	{
		std::fstream file(path, std::ios::in | std::ios::binary | std::ios::ate);
		if (file.fail())
		{
			std::cout << "Cound not open " << path << "\n";
			return false;
		}

		unsigned size = (unsigned)file.tellg();
		file.seekg(0);
		str.clear();
		str.reserve(size);

		char* buffer = new char[size];
		file.read(buffer, size);
		file.close();

		unsigned line = 0;

		for (unsigned i = 0; i < size; ++i)
		{
			char c = char(*(buffer + i)); //ensure copying!

			if (c == 13)
				c = '\n'; //Evil carriage return

			if (c == '\n')
			{
				if (i > 0 && str[str.size() - 1] == '\n') //More evil carriage return
					continue;
				else
					++line;
			}

			if (c < 32 && c != 10) //check for validity. char(10)='\n'!
			{
				std::string err = "Invalid character (" + ToString(c) + "). Ignoring...";
				Warning(err.c_str(), line);
			}
			else
			{
				str.push_back(c);
			}
		}

		if (str.size() == 0)
		{
			std::cout << "Could not read data from " << path << ", or file is empty.\n";
			return false;
		}
		if (str[str.size() - 1] == '\n' || str[str.size() - 1] == '\0')
			str[str.size() - 1] = SC::END;
		else
			str.push_back(SC::END);
		str.shrink_to_fit();
		delete[]buffer;

		return true;
	}


	char Scanner::next(unsigned steps)
	{
		index += steps;
		c = tolower(str[index - 1]);

		if (c == '\n')
		{
			c = SC::SPACE;
		}
		else if (c == '\t')
		{
			c = SC::SPACE;
		}

		return c;
	}


	char Scanner::back(unsigned steps)
	{

		if (index >= steps)
		{
			index -= steps;
			if (c == '\n')
			{
				c = SC::SPACE;
			}
			else
				c = tolower(str[index]);
		}
		else
			c = SC::UNDEF;
		return c;
	}

	char * Scanner::pointer()
	{
		return &str[index - 1];
	}

	unsigned Scanner::getIndex() //Need to modify these two
	{
		return index;
	}

	unsigned Scanner::getLine()
	{
		unsigned lines = 1;
		for (unsigned i = 0; i < index; ++i)
		{
			if (str[i] == '\n') ++lines;
		}
		return lines;
	}
