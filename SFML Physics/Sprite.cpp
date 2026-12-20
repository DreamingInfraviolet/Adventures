#include "stdafx.h"
#include "Sprite.h"
#include "DrawableBase.h"
#include "SpriteInstance.h"
#include "Circle.h"

	Sprite::Sprite()
	{
	}

	Sprite::Sprite(const Sprite& sprite)
	{

	}

	Sprite::~Sprite(){}

	bool Sprite::load(const char* file)
	{
		bool result = m_texture.loadFromFile(file);
		if (result)
		{
			return true;
		}
		return false;
	}

	Drawable_Base* Sprite::createInstance(DrawType type)
	{
		Drawable_Base* spr;
		switch (type)
		{
		case DT_CIRCLE:
			spr = new Circle(this);
			break;
		case DT_IMAGE:
			spr = new SpriteInstance(this);
			break;
		default:
			return nullptr;
		}
			stateptr->world().registerInstance(spr);
			instances.push_back(spr);
			return spr;
	}

	void Sprite::drawAll()
	{
		for (int i = instances.size()-1; i>-1; --i)
		{
			instances[i]->draw();
		}
	}
