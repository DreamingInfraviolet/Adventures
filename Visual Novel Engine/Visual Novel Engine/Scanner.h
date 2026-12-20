#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include "Error.h"
namespace SC
{
	const char UNDEF = 0;
	const char END = 1;
	const char SPACE = ' '; //Don't change this
}




class Scanner
{
private:
	friend class Lexer;
	std::string str;
	unsigned index;
public:
	char c;

	Scanner();

	std::string substring(unsigned start, unsigned end);

	void reset();
	bool load(const char path[]);


	char next(unsigned steps = 1);


	char back(unsigned steps = 1);

	char * pointer();

	unsigned getIndex(); //Need to modify these two
	unsigned getLine();
};
