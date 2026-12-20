#pragma once
#include <string>
#include <vector>

class Expression;

class Choice
{
public:
	std::string title;
	std::string description;
	//std::vector<std::pair<Expression, unsigned> > paths;
	//bool eval(); //evaluate which path to take. Returns false if none.
};
