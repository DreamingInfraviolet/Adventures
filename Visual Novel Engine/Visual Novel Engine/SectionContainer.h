#pragma once
#include <vector>
#include <map>
#include <string>
#include "Image.h"
#include "Error.h"
#include "Action.h"

/*
How it works:
Each section can have the following, and must manage their memory:
Sections,
Variables,
Expression,
Scenes,
Menus,
Actions upon entry,
Image,
EnterCounter,
name.
*/

using namespace std;

class Scene;
class Expression;
class Menu;
class Action;

class Section;
class SectionContainer;


//Note: Must use pair<name,sec>
class SectionRaw;
class Section
{
	friend class SectionRaw;

	Section* parent;
	

	Section(Section* root_, std::string* name_)
	{
		parent = root_;
		name = name_;
	}

public:

	///Payload
	vector<Section*> sections; //Handle=index
	vector<Variables::Variable*> variables;
	vector<Scene*> scenes;
	vector<Expression*> expressions;
	vector<Actions::Action*> actions;
	Menu* menu;
	Image* image;
	unsigned EnterCounter = 0;
	string* name;
	///



	Section()
	{
		parent = this;
		name = nullptr;
	}


	unsigned getEnterCount()
	{
		return EnterCounter;
	}
};

//Note: Must use pair<name,sec>
class SectionRaw
{
public:
	friend class SectionContainerRaw;
	///Payload
	map<string, SectionRaw*> sections;
	map<string, Variables::Variable*> variables;
	map<string, Scene*> scenes;
	vector<Actions::Action*> actions;
	const string* name;
	Menu* menu;
	Image* image;
	SectionRaw* parent;
	///

	~SectionRaw()
	{
		
	}

	SectionRaw()
	{
		parent = this;
		name = nullptr;
	}
	SectionRaw(SectionRaw* root_, const std::string* name_)
	{
		parent = root_;
		name = name_;
	}
	const string& getName()
	{
		return *name;
	}

	//Note: Loses Sections detail.
	Section& fromRaw()
	{
		Section out;
		out.sections.reserve(sections.size());
		out.variables.reserve(variables.size());
		out.scenes.reserve(scenes.size());
		out.expressions.reserve(expressions.size());
		out.actions.reserve(actions.size());
		for (auto it = sections.begin(); it != sections.end(); ++it) //Convert all subsections.
		{
			out.sections.push_back(&it->second->fromRaw());
		}
		for (auto it = variables.begin(); it != variables.end(); ++it)
			out.variables.push_back(it->second);
		for (auto it = scenes.begin(); it != scenes.end(); ++it)
			out.scenes.push_back(it->second);
		for (auto it = expressions.begin(); it != expressions.end(); ++it)
			out.expressions.push_back((*it));
		for (auto it = actions.begin(); it != actions.end(); ++it)
			out.actions.push_back((*it));
		out.menu = menu;
		out.image = image;
		return out;
	}
};


class SectionContainer
{
	pair<string, Section> root;

	Section* ptr_;

public:

	SectionContainer()
	{
		root.second.name = &root.first;
		ptr_ == &root.second;
	}

	Section* ptr()
	{
		return ptr_;
	}


};



class SectionContainerRaw
{
	pair<string, SectionRaw> root;

	SectionRaw* ptr_;

public:

	SectionContainerRaw()
	{
		root.first = "default";
		root.second.name = &root.first;
		ptr_ == &root.second;
	}

	SectionRaw* ptr()
	{
		return ptr_;
	}

	const string& getName()
	{
		return ptr_->getName();
	}

	bool enter(const string& name)
	{
		map<string, SectionRaw*>::iterator it = ptr_->sections.find(name);
		if (it == ptr_->sections.end())
		{
			Error("Attempting to use invalid section.\n");
			return false;
		}
		ptr_ = *(&it->second);
		return true;
	}

	bool back()
	{
		if (ptr_->parent != nullptr)
		{
			ptr_ = ptr_->parent;
			return true;
		}
		else
			return false;
	}

	bool addAndEnterSection(const string& name)
	{
		if (ptr_->sections.find(name) == ptr_->sections.end())
		{
			SectionRaw* sec;
			auto it = ptr_->sections.insert(make_pair(name, sec));
			SectionRaw* sec = new SectionRaw(ptr_, &it.first->first);

			ptr_ = sec;
			return true;
		}

		else
		{
			Error("Section redefenition.\n");
			return false;
		}

	}

	bool addVariable(const string& name, Variables::Variable* var_)
	{
		if (ptr_->variables.count(name) != 0)
		{
			Error("Variable redefinition.\n");
			return false;
		}
		ptr_->variables[name] = var_;
		return true;
	}

	void addAction(Actions::Action* act)
	{
		ptr_->actions.push_back(act);
	}

	Variables::Variable* getVariable(const string& name) const
	{
		auto it = ptr_->variables.find(name);
		if (it == ptr_->variables.end())
			return nullptr;
		else
			return it->second;
	}

};