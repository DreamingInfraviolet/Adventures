#include "SpriteInstance.h"

	SpriteInstance::SpriteInstance(Sprite* parent)
	{
		angle = 0;
		this->parent = parent;
		this->parent->children.push_back(this);
		index = this->parent->children.size()-1;
		scalex=1;
		scaley=1;
	}
	SpriteInstance::SpriteInstance(Sprite* parent, float x, float y)
	{
		setPosition (x,y);
		this->parent = parent;
		this->parent->children.push_back(this);
		index = this->parent->children.size()-1;
		scalex=1;
		scaley=1;
		angle = 0;
	}
	void SpriteInstance::rotate (float angle)
	{
		this->angle = fmod(this->angle-angle,2.f*PI);
		//matrix*= rotationMat2D (angle+this->angle);
		float costheta = float(cos(this->angle));
		float sintheta = float(sin(this->angle));
		matrix.m[0][0]= costheta*scalex;
		matrix.m[1][0]= -sintheta*scaley;
		matrix.m[0][1]= sintheta*scalex;
		matrix.m[1][1]= costheta*scaley;
		
	}
	void SpriteInstance::setRotation (float angle)
	{
		this->angle = -fmod (angle,2.f*PI);
		float costheta = float(cos(this->angle));
		float sintheta = float(sin(this->angle));
		matrix.m[0][0]= costheta*scalex;
		matrix.m[1][0]= -sintheta*scaley;
		matrix.m[0][1]= sintheta*scalex;
		matrix.m[1][1]= costheta*scaley;
	}
	void SpriteInstance::move (float x, float y)
	{
		matrix.m[2][0] += x;
		matrix.m[2][1] += y;
	}
	void SpriteInstance::setPosition (float x, float y)
	{
		matrix.m[2][0] = x;
		matrix.m[2][1] = y;
	}
	void SpriteInstance::scale (float x, float y)
	{
		matrix.m[0][0]*=x;
		matrix.m[1][0]*=y;
		matrix.m[0][1]*=x;
		matrix.m[1][1]*=y;
		scalex=x;
		scaley=y;
	}
	void SpriteInstance::setScale (float x, float y)
	{
		float multx = x/scalex, multy = y/scaley;
		matrix.m[0][0]*=multx;
		matrix.m[1][0]*=multy;
		matrix.m[0][1]*=multx;
		matrix.m[1][1]*=multy;
		scalex*=x;
		scaley*=y;
	}
	void SpriteInstance::changeParent (Sprite* newParent)
	{
	this->parent->forgetChild(index);
	this->parent = parent;
	this->parent->children.push_back(this);
	index = this->parent->children.size()-1;
	}
