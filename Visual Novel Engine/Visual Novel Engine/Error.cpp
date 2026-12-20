#include <string>
#include <sstream>
#include <iostream>
#include "Error.h"

std::string ToString(int num)
{
	std::ostringstream stream;
	stream << num;
	return stream.str();
}

void Error(const char error[], unsigned line)
{
	if (line == NPOS)
		std::cout << "ERROR: " << error << "\n";
	else
		std::cout << "ERROR (Line " << line << ") : " << error << "\n";
}

void Warning(const char error[], unsigned line)
{
	if (line == NPOS)
		std::cout << "WARNING: " << error << "\n";
	else
		std::cout << "WARNING (Line " << line << ") : " << error << "\n";
}