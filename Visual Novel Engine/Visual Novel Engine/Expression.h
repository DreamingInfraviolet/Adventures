#pragma once
#include "Tokens.h"
#include "Error.h"
#include "Variables.h"
#include <vector>

class GameState;

class Expression
{
private:
	bool processed = false;
	std::vector<Token> expression; //std::map <std::string, std::pair<Variables::Var, char*> >
	GameState* state = nullptr;

	bool isOperator(Token t);
	bool isEnd(Token t);
	unsigned precedence(Token t);
public:
	void clear();
	void addToken(Token t, const std::string* data=nullptr);
	bool parse();
	Variables::Value* evaluate()
	{
		using namespace Tokens;
		if (!processed)
		{
			Error("Attempting to evaluate an unprocessed expression.\n");
			return nullptr;
		}
		for (int i = 0; i != -1; --i)
		{

			switch (expression[i])
			{
			case NUMBER:
			}
		}
	}
};



class ConditionalSelection
{
	std::vector<Token> tokens;
	vector<Expression*> expressions;

public:
	void addToken(Token t)
	{
		tokens.push_back(t);
	}
	void addExpression(Expression& exp)
	{
		expressions.push_back(&exp);
	}
	bool check()
	{
		//Check all expressions are valid:
		for (unsigned i = 0; i < expressions.size(); ++i)
		{
			if (!expressions[i]->parse())
			{
				Error("Invalid expression in conditional selection.\n");
				return false;
			}
		}
		unsigned ifCount = 0, elseCount = 0;
		for (unsigned i = 0; i < tokens.size(); ++i)
		{
			if (tokens[i] == Tokens::IF)
			{
				++ifCount;
			}
			else if (tokens[i] == Tokens::ELSE)
			{
				++elseCount;
			}
			else
			{
				Error("Invalid token in conditional selection.\n");
				return false;
			}
		}
		return (ifCount < elseCount) ? false:true;
	}



};