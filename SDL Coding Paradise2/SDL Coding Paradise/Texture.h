#pragma once
#include <iostream>
#include <SDL.h>
#include "GL/glew.h"
#include "SOIL.h"
#include <SDL_opengl.h>
#include <fstream>
#include <string>
class Texture
{
public:
	
bool loaded;
unsigned size;

GLuint textureid;
GLenum type;
int height, width, channels;

Texture ();
~Texture ();

//create OpenGL texture.
//Returns 0 if failed. Overwrites all previous information.
bool load (const char location [], bool square = false);

void clear ();
};
