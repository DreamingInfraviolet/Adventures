#include "Expression.h"
#include "GameState.h"

	bool Expression::isOperator(Token t)
	{
		using namespace Tokens;
		return (t == PLUS || t == MINUS || t == MULT || t == DIV || t == POW || t == MOD
			|| t == OR || t == AND || t == NOT);
	}
	bool Expression::isEnd(Token t)
	{
		using namespace Tokens;
		return (t == END || t == PERIOD || t == SEMICOLON);
	}

	unsigned Expression::precedence(Token t)
	{
		using namespace Tokens;
		switch (t)
		{
		case PLUS:
			return 1;
			break;
		case MINUS:
			return 1;
			break;
		case NOT:
			return 1;
			break;
		case MULT:
			return 2;
			break;
		case DIV:
			return 2;
			break;
		case MOD:
			return 2;
			break;
		case POW:
			return 3;
			break;
		case AND:
			return 4;
		case OR:
			return 5;
		default:
			Error("Invalid token for precedence check.\n");
			return 0;
		}
	}

	void Expression::clear()
	{
		expression.clear();
		processed = false;
	}
	void Expression::addToken(Token t, const std::string* data)
	{
		expression.push_back(t);
		using namespace Tokens;
		if (data!=nullptr)
			this->data.push_back(*data);
	}
	bool Expression::parse()
	{
		using namespace std;
		vector<Token> out;
		vector<Token> stack;
		expression.clear();
		using namespace Tokens;
		unsigned index = 0;

		while (index!=expression.size())
		{
			if (processed)
				return true;

			Token t = expression[index];

			if (t == NAME || t == NUMBER)
			{
				expression.push_back(t);
			}
			else if (t == FUNCTION)
			{
				stack.push_back(t);
			}
			else if (t == COMMA)
			{
				while (stack.back() != OPENPAR)
				{
					if (isEnd(expression[index]))
					{
						Error("End of file reached before expression could be evaluated.\n");
						return false;
					}
					if (stack.size() == 0)
					{
						Error("Mismatched parentheses or a misplaces comma encountered.\n");
						return false;
					}
					++index;

					expression.push_back(stack.back()); //back returns reference. Check for dangers.
					stack.pop_back();
				}
			}
			else if (isOperator(t))
			{
				if (stack.size() > 0)
				{
					while (isOperator(stack.back()) &&
						((t != POW && t != NOT && precedence(t) <= precedence(stack.back())) || //If left-assoc and lower precendence
						precedence(t) < precedence(stack.back())))
					{
						expression.push_back(stack.back());
						stack.pop_back();
					}
				}
				stack.push_back(t);
			}
			else if (t == OPENPAR)
			{
				stack.push_back(t);
			}
			else if (t == CLOSEPAR)
			{
				//Ended here!
				while (stack.back() != OPENPAR)
				{
					if (stack.size() == 0)
					{
						Error("Mismatched parentheses.\n");
						return false;
					}
					expression.push_back(stack.back());
					stack.pop_back();
				}
				stack.pop_back();
				if (stack.back() == FUNCTION)
				{
					expression.push_back(stack.back());
					stack.pop_back();
				}
			}
			else
			{
				Error("Unexpected token in expression.\n");
				return false;
			}
			++index;
		}
		if (!isOperator(expression[index]) && expression[index] != FUNCTION&&
			expression[index] != NAME&&expression[index] != OPENPAR&&expression[index] != CLOSEPAR)
		{
			while (stack.size() > 0)
			{
				if (stack.back() == OPENPAR || stack.back() == CLOSEPAR)
				{
					Error("Mismatched parentheses.\n");
					return false;
				}
				expression.push_back(stack.back());
				stack.pop_back();
			}
		}
		expression = out;
		processed = true;
		return true;
	}
