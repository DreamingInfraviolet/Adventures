#include "Parser.h"
#include "Lexer.h"
#include "GameState.h"
#include "image.h"
#include "Choice.h"
#include "Variables.h"
#include "Action.h"
#include <fstream>
#include <iostream>


std::string Parser::evalString()
{
	string str;
	using namespace Tokens;
	if (lexer->next() == QUOTE)
	{
		str = lexer->getString();
	}
	else if (lexer->token == SECTION)
	{
		string path = lexer->getString();
		fstream file(path, ios::in | ios::binary | ios::ate);
		{
			if (file.fail())
			{
				std::cout << "Cound not open " << path << "\n";
				flagStringEval = false;
				return string();
			}
			unsigned size = (unsigned)file.tellg();
			file.seekg(0);
			string str;
			str.clear();
			str.reserve(size);

			char *buffer = new char[size];
			file.read(buffer, size);
			file.close();

			for (unsigned i = 0; i < size; ++i)
			{
				char c = char(*(buffer + i));	// ensure copying!
				if (c == 13)
					c = '\n';	// Evil carriage return

				if (c < 32 && c != 10)	// check for validity. char(10)='\n'!
				{
					string err =
						"Invalid character (" + ToString(c) + ") in file " +
						path + ". Ignoring...";
					Warning(err.c_str());
				}
				else if ((c != '\n')
					|| i != size - 1 || char(*(buffer + i + 1)) == '\n')
					str.push_back(c);
			}
			delete[]buffer;
			if (str.size() == 0)
			{
				cout << "Could not read data from " << path <<
					", or file is empty.\n";
				flagStringEval = false;
				return string();
			}
			if (str[str.size() - 1] == '\n' || str[str.size() - 1] == '\0')
				str.pop_back();
		}
		return str;
	}
	else
	{
		flagStringEval = false;
		return string();
	}
	//Check for concatenation:
	while (lexer->next() == PLUS)
	{
		string str2 = evalString();
		if (!flagStringEval)
		{
			Error("Could not perform string concatenation.\n", lexer->getLine());
			return string();
		}
		else
			str += str2;
	}
	flagStringEval = true;
	return str;
}

bool Parser::loadFile(const char path[])
{
	lexer = new Lexer();
	return lexer->loadFile(path);
}
Parser::~Parser()
{
	if (lexer != nullptr)
		delete lexer;
}
void Parser::setGameState(GameStateRaw & state_)
{
	state = &state_;
}

bool Parser::evalChoice()
{

}

bool Parser::evalScene()
{
	using namespace Tokens;

	if (lexer->next() != NAME)
	{
		Error("Scene name expected after 'scene' token.\n");
		return false;
	}

	string name = lexer->getString();
	SceneRaw* scene = new SceneRaw (name);

	if (lexer->next() != OPENSEC)
	{
		Error("'{' expected after 'menu'.\n", lexer->getLine());
		return false;
	}
	// /
	while (lexer->next() != CLOSESEC)
	{
		switch (lexer->token)
		{

		case NAME:	//Manipulating variable.
			if (!evalName(scene))
				return false;
		case NEW:	//Creating scene variable.
			if (!evalNew(scene))
				return false;
			break;
		case IMAGE: //Setting image. Done only once.
			if (scene->image != nullptr)
			{
				Error("Image redefenition in scene.\n", lexer->getLine());
				return false;
			}
			else
			{
				if (lexer->next() != EQUAL)
				{
					Error("Expected '=' after 'image'.\n", lexer->getLine());
					return false;
				}
				string path = evalString().c_str();
				if (path.size() == 0)
				{
					return false;
				}
				Image* img = new Image;
				if (!img->load(path.c_str()))
				{
					delete img;
					return false;
				}
				scene->image = img;
				if (lexer->next() != PERIOD)
				{
					Error("Expected '.' after image path.\n", lexer->getLine());
					return false;
				}
			}
			break;
		case CHOICE:
			if (!evalChoice())
				return false;
			break;
		default:
		{
				   Error("'}' expected at the end of menu definition.\n",
					   lexer->getLine());
				   break;
		}
		}
	}
	// /

}

Expression* Parser::evalExpression()
{
	using namespace Tokens;
	Expression* exp;
	while (lexer->next() != PERIOD) //init expression
	{
		if (lexer->token == END)
		{
			Error("End of file reached before '.' encountered.\n",
				lexer->getLine());
			delete exp;
			return nullptr;
		}
		if (lexer->token == NUMBER || lexer->token == FUNCTION
			|| lexer->token == NAME)
			exp->addToken(lexer->next(), &lexer->getString());
		else
			exp->addToken(lexer->next());
	}
	if (!exp->parse())
	{
		Error("Unable to parse expression.\n", lexer->getLine());
		delete exp;
		return nullptr;
	}
	return exp;
}

bool Parser::evalNew(SceneRaw* sceneptr) //Whether it's new in a scene, or otherwise
{
	using namespace Tokens;
	if (lexer->next() != NAME)
	{
		Error("Expected variable name after 'new'.\n");
		return false;
	}

	string name = lexer->getString();

	if (lexer->next() == EQUAL) //Assignment is intended.
	{
		/*
		Create variable as normal,
		Create expression and test it,
		Create action,
		combine the two. Later, match all expressions with correct variable pointers.
		*/


		Variables::Variable* var = new Variables::Variable;
		if (sceneptr == nullptr)
		{
			if (!state->sections.addVariable(name, var))
			{
				Error("Variable redefenition.\n", lexer->getLine());
				return false;
			}
		}
		else
		{
			if (!sceneptr->addVariable(name, var))
			{
				Error("Variable redefenition.\n", lexer->getLine());
				return false;
			}
		}

		Expression* exp = evalExpression();
		if (exp == nullptr)
			return false;

		Actions::Assignment* act = new Actions::Assignment(var, exp);

		if (sceneptr == nullptr)
		{
			state->sections.addAction(act);
		}
		else
		{
			sceneptr->addAction(act);
		}
		
	}
	else if (lexer->token == PERIOD) //Uninitialised var. Init to default.
	{
		Variables::Variable* var = new Variables::Variable;
		if (sceneptr == nullptr)
		{
			if (!state->sections.addVariable(name, var))
			{
				Error("Variable redefenition.\n", lexer->getLine());
				return false;
			}
		}
		else
		{
			if (!sceneptr->addVariable(name, var))
			{
				Error("Variable redefenition.\n", lexer->getLine());
				return false;
			}
		}
	}
	else //Else, what? Error!
	{
		Error("Expected '.' or '=' after variable definition.\n");
		return false;
	}
}

bool Parser::evalName(SceneRaw* sceneptr)
{
	using namespace Tokens;

	string name = lexer->getString();

	if (lexer->next() == EQUAL) //Assignment is intended.
	{
		Expression* exp = evalExpression();
		if (exp == nullptr)
			return false;

		Actions::Assignment* act;

		if (sceneptr != nullptr)
		{
			act = new Actions::Assignment(state->sections.getVariable(name), exp);
			state->sections.addAction(act);
		}
		else
		{
			act = new Actions::Assignment(sceneptr->getVariable(name), exp);
			sceneptr->addAction(act);
		}
	}
	else //otherwise stuff like var/2., etc.
	{
		lexer->back(); //Initial name is both the variable, and part of the expression.
		Expression* exp = evalExpression();
		if (exp == nullptr)
			return false;
		Actions::Assignment* act;
		if (sceneptr != nullptr)
		{
			act = new Actions::Assignment(state->sections.getVariable(name), exp);
			state->sections.addAction(act);
		}
		else
		{
			act = new Actions::Assignment(sceneptr->getVariable(name), exp);
			sceneptr->addAction(act);
		}
	}
}

bool Parser::evalMenu()
{
	using namespace Tokens;
	if (lexer->next() != OPENSEC)
	{
		Error("'{' expected after 'menu'.\n", lexer->getLine());
		return false;
	}
	// /
	while (lexer->next() != CLOSESEC)
	{
		switch (lexer->token)
		{

		}
	}
	// /

}

bool Parser::evalSection()
{
	using namespace Tokens;
	if (lexer->token == SCENE)
	{
		if (!evalScene())
			return false;
	}
	else if (lexer->token == SECTION)
	{
		string secName = lexer->getString();

		if (lexer->next() != OPENSEC)
		{
			Error("'{' expected at the start of a new section.\n",
				lexer->getLine());
			return false;
		}
		//////
		if (!state->sections.addAndEnterSection(secName)) //Enter and then evaluate the new section
			return false;

		if (!evalSection())
			return false;
		//////
		if (lexer->next() != CLOSESEC)
		{
			Error("'}' expected at end of section.\n", lexer->getLine());
			return false;
		}
		state->sections.back(); //Return from the section
	}
	else if (lexer->token == MENU)
	{
		if (!evalMenu())
		{
			return false;
		}
	}
	else if (lexer->token == NEW)
	{
		if (!evalNew())
			return false;
	}
	else if (lexer->token == CLOSESEC)
	{
		lexer->back();
		return true;
	}
	else
	{
		Error("Invalid item. Must be a section, menu, or scene!\n",
			lexer->getLine());
		return false;
	}
	return true;
}

bool Parser::process()
{
	using namespace Tokens;

	while (lexer->next() != END)
	{
		if (!evalSection())
			return false;
	}
	return true;

	// evaluate all new variable values here.
}

/*
scene test:
{
"This is the title.".
"THIS IS THE TEXT!!!!!".

image "test.txt".

}
*/