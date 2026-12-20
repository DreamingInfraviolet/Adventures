#pragma once
#include "Tokens.h"
#include <vector>
#include <cctype>
class Scanner;
class Lexer
{
private:
	Scanner* scanner=nullptr;
	std::vector <std::pair<unsigned, unsigned> > strings; //Stores strings (text,names) <startcharpos, endcharpos+1>
	std::vector <std::pair<Token, unsigned> > tokens; //Token, pos in scanner

	unsigned strIndex;
	unsigned index;

	bool match(const char str[]);

	bool isPrimitiveToken(char c);
public:
	Token token;

	Lexer();
	Token peek();
	Token next();
	Token back();
	std::string getString();
	unsigned getLine();
	bool loadFile(const char path[]);
	bool process();

	~Lexer();
};
