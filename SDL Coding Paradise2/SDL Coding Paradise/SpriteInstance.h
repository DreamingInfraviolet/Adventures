#pragma once
#include "matrix.h"
#include "Sprite.h"
#include "mathdrak.h"

class SpriteInstance
{
	Sprite* parent;
public:

	friend class Sprite;

	math::mat3 matrix;
	math::mat3 rotMat;
	unsigned index;

	float scalex, scaley; 

	float angle;

	SpriteInstance (Sprite* parent);
	SpriteInstance (Sprite* parent, float x, float y);
	void rotate (float angle);
	void setRotation (float angle);
	void move (float x, float y);
	void setPosition (float x, float y);
	void changeParent (Sprite* newParent);
	void scale (float x, float y);
	void setScale (float x, float y);
};