#pragma once
#include "stdafx.h"
#include "World.h"
#include "Circle.h"
#include "physics.h"
#include "State.h"

	World::World(){}
	World::World(const World&) {}
	World::~World()
	{
		for (unsigned i = 0; i < objects.size(); ++i)
		{
			delete objects[i];
		}
	}

	Sprite* World::createSprite()
	{
		Sprite* sprite = new Sprite;
		Sprite* snapshotobj = new Sprite;
		objects.push_back(sprite);
		return sprite;
	}
	void World::draw()
	{
		for (int i = objects.size()-1; i>-1; --i)
		{
			objects[i]->drawAll();
		}
	}

	void World::advancePhysics()
	{
		//Update snapsot
		for (unsigned i = 0; i < physicsWorld.size(); ++i)
		{
			if (physicsWorld[i]->updateSnapshot())
			{
				*physicsSnapshot[i] = *physicsWorld[i];
			}
		}

		//Perform physics
		for (unsigned i = 0; i < physicsWorld.size(); ++i)
		{
			
		}

		//Testing though...
		Circle& c1 = *reinterpret_cast<Circle*>(physicsWorld[0]);
		Circle& c2 = *reinterpret_cast<Circle*>(physicsWorld[1]);
		

		CircleCircleIntersection intersect = predictFutureIntersectionCurcleCircle(c1,c2);
		if (intersect.intersects)
		{
			stateptr->dd().addCrosshair(intersect.p1);
		}
	}

	void World::registerInstance(Drawable_Base* obj)
	{
		physicsWorld.push_back(obj);
		physicsSnapshot.push_back(obj);
	}