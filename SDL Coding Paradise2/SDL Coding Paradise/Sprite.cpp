#pragma once
#define SCALE_FACTOR 0.0006f

#include "Sprite.h"
#include "SpriteInstance.h"


Sprite::Sprite (const char* path)
{
	if (path != nullptr)
		load (path);

	shaderid = 0, MVMatrixid = 0;

	float halfw = width/2.f, halfh=height/2.f, floath = (float)height, floatw = float(width);

	//Initialise the particle, setting the vertices and the UV positions in the same attribute.
	data[0] = (-halfw)*SCALE_FACTOR; data[1] = (-halfh)*SCALE_FACTOR;  data[2] = 0.f; data[3] = floath;
	data[4] = (+halfw)*SCALE_FACTOR; data[5] = (-halfh)*SCALE_FACTOR;  data[6] = floatw; data[7] = floath;
	data[8] = (-halfw)*SCALE_FACTOR; data[9] = (+halfh)*SCALE_FACTOR;  data[10] = 0.f; data[11] = 0.f;
	data[12] = (-halfw)*SCALE_FACTOR; data[13] = (+halfh)*SCALE_FACTOR;data[14] = 0.f; data[15] = 0.f;
	data[16] = (+halfw)*SCALE_FACTOR; data[17] = (-halfh)*SCALE_FACTOR;data[18] = floatw; data[19] = floath;
	data[20] = (+halfw)*SCALE_FACTOR; data[21] = (+halfh)*SCALE_FACTOR;data[22] = floatw; data[23] = 0.f;
	

	glGenBuffers (1, &id);
	glBindBuffer (GL_ARRAY_BUFFER, id);
	glBufferData (GL_ARRAY_BUFFER, 24*sizeof(float), data, GL_STATIC_DRAW);
	glBindBuffer (GL_ARRAY_BUFFER, 0);
}
Sprite::~Sprite()
{
	deleteAll();
}





void Sprite::setShader (GLuint program)
{
	shaderid = program;
	MVMatrixid = glGetUniformLocation (program, "MVMatrix");
}


void Sprite::forgetChild (unsigned index)
{
	children.erase(children.begin()+index, children.begin()+(index+1));
	for (unsigned i = index; i < children.size(); ++i)
	{
		--children[i]->index;
	}
}

void Sprite::drawAll ()
{
	glEnableVertexAttribArray(0);
	glUseProgram (shaderid);
	glBindBuffer (GL_ARRAY_BUFFER, id);
	glBindTexture (type, textureid);
	glVertexAttribPointer (0, 4, GL_FLOAT, GL_TRUE, 0, nullptr);
	extern math::mat3 projectionMatrix_g;
	math::mat3 matrix;

	for (unsigned i = 0; i < children.size(); ++i)
	{
		
		matrix = children[i]->matrix;//projectionMatrix_g;
		glUniformMatrix3fv (MVMatrixid, 1, 1, &matrix.m[0][0]);
		glDrawArrays (GL_TRIANGLES, 0, 24*sizeof(float));
	}


	glBindBuffer (GL_ARRAY_BUFFER, 0);
	glUseProgram (0);

	glDisableVertexAttribArray(0);
}

void Sprite::takeChild (SpriteInstance* child)
{
	child->changeParent (this);
}

SpriteInstance* Sprite::addInstance ()
{
	SpriteInstance* inst = new SpriteInstance(this);
	return inst;
}

SpriteInstance* Sprite::addInstance (float x, float y)
{
	SpriteInstance* inst = new SpriteInstance(this, x, y);
	return inst;
}

void Sprite::deleteAll ()
{
	for (unsigned i = 0; i < children.size(); ++i)
	{
		delete children[i];
	}
}

void Sprite::deleteChild(unsigned index)
{
	children.erase(children.begin()+index, children.begin()+(index+1));
	for (unsigned i = index; i < children.size(); ++i)
	{
		--children[i]->index;
	}
}