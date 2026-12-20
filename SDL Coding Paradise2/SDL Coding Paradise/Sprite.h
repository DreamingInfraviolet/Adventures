#pragma once
#include "Texture.h"
#include <iostream>
#include <SDL.h>
#include "GL/glew.h"
#include "SOIL.h"
#include <SDL_opengl.h>
#include <fstream>
#include <string>
#include <vector>
#include "Texture.h"

class SpriteInstance;

class Sprite:public Texture
{
	friend class SpriteInstance;
	void forgetChild (unsigned index);

	std::vector<SpriteInstance*> children;
	float data [24];
	unsigned id;
public:
	Sprite (const char* path = nullptr);
	~Sprite();

	GLint MVMatrixid;
	GLuint shaderid;

	SpriteInstance* addInstance ();
	SpriteInstance* addInstance (float x, float y);

	void drawAll();

	SpriteInstance* operator [] (unsigned index) {return children[index];}
	unsigned size () {return children.size();}

	void setShader (GLuint program);
	void takeChild (SpriteInstance* child);
	void deleteAll ();
	void deleteChild(unsigned index);
};