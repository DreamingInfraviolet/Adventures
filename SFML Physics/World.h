#pragma once
#include "stdafx.h"
#include "DrawableBase.h"
#include "Sprite.h"
/**
A double buffered world for rendering and physics.
*/
class Drawable_Base;
class World
{
private:
	std::vector<Sprite*> objects;

	std::vector<Drawable_Base*> physicsWorld;
	std::vector<Drawable_Base*> physicsSnapshot;

public:
	World();
	World(const World&);
	~World();

	Sprite* createSprite();
	void registerInstance(Drawable_Base*);
	void advancePhysics();
	void draw();
};