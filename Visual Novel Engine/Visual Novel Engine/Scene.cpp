#include "Scene.h"
#include "Choice.h"


	Scene::Scene(std::string& text_)
	{
		text = text_;
		end = false;
	}
	void Scene::prepare()
	{
		activeChoices.clear();
		for (unsigned i = 0; i < choices.size(); ++i)
		{
			//if (choices[i].eval()) activeChoices.push_back(&choices[i]);
		}
		if (activeChoices.size() == 0)
			end = true;
		else
			end = false;
	}
	void Scene::addChoice(Choice c)
	{
		choices.push_back(c);
	}

	bool Scene::isEnd()
	{
		return end;
	}
