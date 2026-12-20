#pragma once
#include "Error.h"
#include <string>
#include <map>
class GameState;
class Lexer;
class Parser
{
private:
	Lexer* lexer;
	GameStateRaw* state;

	bool flagStringEval = false;
	bool flagBoolChoiceEval = false;

	std::string evalString(); //Evaluates and concatenates all immediate strings, from file or literal.

	bool evalScene();
	bool evalSection();
	bool evalMenu();
	bool evalNew(SceneRaw* sceneptr=nullptr);
	bool evalName(SceneRaw* sceneptr=nullptr);
	bool evalChoice();
	Expression* evalExpression();


public:

	bool loadFile(const char path[]);
	void setGameState(GameStateRaw& state_);
	bool process();

	~Parser();
};
