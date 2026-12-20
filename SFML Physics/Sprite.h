#pragma once
#include "stdafx.h"
#include "DrawableBase.h"
class SpriteInstance;




class Sprite
{
private:
	sf::Texture m_texture;
	std::vector<Drawable_Base*> instances;
	friend class Drawable_Base;
public:
	Sprite();
	Sprite(const Sprite& sprite);
	~Sprite();

	bool load(const char* file);
	Drawable_Base* createInstance(DrawType);
	void drawAll();
};