#pragma once
#include <map>
#include <vector>
#include <string>
#include "Choice.h"
#include "image.h"
class SceneRaw
{
private:
	bool end;
public:
	std::string text;
	std::vector <Choice> choices;

	Image* image=nullptr;

	vector<Actions::Action*> actions;
	map<string, Variables::Variable*> variables;

	SceneRaw(std::string& text_);
	void prepare();
	void addChoice(Choice c);

	bool addVariable(const string& name, Variables::Variable* var_)
	{
		if (variables.count(name) != 0)
		{
			Error("Variable redefinition.\n");
			return false;
		}
		variables[name] = var_;
		return true;
	}

	Variables::Variable* getVariable(const string& name) const
	{
		auto it = variables.find(name);
		if (it == variables.end())
			return nullptr;
		else
			return it->second;
	}

	void addAction(Actions::Action* act)
	{
		actions.push_back(act);
	}

};