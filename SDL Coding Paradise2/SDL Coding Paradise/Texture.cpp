#include "Texture.h"
Texture::Texture ()
{
loaded = false;
height = 0;
width = 0;
channels = 0;
type = 0;
}

Texture::~Texture ()
{
if (loaded)
{
glDeleteTextures (1, &textureid);
}
}

bool Texture::load (const char location [], bool square)
{
using namespace std;

type = square ? GL_TEXTURE_2D:GL_TEXTURE_RECTANGLE;

std::cout << "Loading image \"" << location << "\"...";

unsigned char* data =  SOIL_load_image (location, &width, &height, &channels, SOIL_LOAD_RGBA);
if (data==NULL)
{
	cout << "SOIL Failed loading image!\n";
	return false;
}
if (square)
{
	if (width!=height)
	{
		std::cout<<"Texture not square!\n";
		return false;
	}
}

glGenTextures (1, &textureid);

glBindTexture (type, textureid);
glTexParameteri (type, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
glTexParameteri (type, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
glTexImage2D (type, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
glBindTexture (type, 0);

SOIL_free_image_data (data);
cout << "done.\n";

loaded = true;
return true;
}

void Texture::clear ()
{
if (loaded)
	glDeleteTextures (1, &textureid);
}

