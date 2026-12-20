#pragma once
#include <vector>
#include "particle.h"
#include "Texture.h"
#include "rand.h"
#include <math.h>

class ParticleEmitter
{
	bool bpaused;
	std::vector<Particle*> children;
	Texture tex;

	float count;
	GLuint posscaleid, sectorsid, stageid;
	GLuint shaderid, id;

public:

	float x, y;

	float decay;
	float direction;
	float spread;
	float scalex;
	float scaley;
	float wind;
	float resistance;

	float data [24];
	float sectors [4];

	short animXSectors, animYSectors;

	ParticleEmitter ()
	{
		x=0;
		y=0;
		decay = 0;
		direction = 0;
		spread = 0;
		count = 0;
		wind=0;
		resistance=0;
		bpaused = false;
		sectors[0]=1;  //count x
		sectors[1]=1;  //count y
		sectors[2]=1; //offset x
		sectors[3]=1;//offset y
		posscaleid = 0;
		shaderid=0;

		data[0] = -0.5f;   data[1] = -0.5f;  data[2] = 0.f; data[3]=1.f;
		data[4] = -0.5f;   data[5] = 0.5f;  data[6] = 0.f; data[7] = 0.f;
		data[8] = 0.5f;   data[9] = -0.5f;  data[10] = 1.f; data[11] = 1.f;
		data[12] = 0.5f; data[13] = -0.5f;data[14] = 1.f; data[15] = 1.f;
		data[16] = 0.5f; data[17] = 0.5f;data[18] = 1.f; data[19] = 0.f;
		data[20] = -0.5f; data[21] = 0.5f;data[22] =0.f; data[23] = 0.f;
		glGenBuffers (1, &id);
		glBindBuffer (GL_ARRAY_BUFFER, id);
		glBufferData (GL_ARRAY_BUFFER, 24*sizeof(float), data, GL_STATIC_DRAW);
		glBindBuffer (GL_ARRAY_BUFFER, 0);

	}

	bool load (const char path [])
	{
		return tex.load(path, true);
	}

	void pause()
	{
		bpaused = true;
	}
	void resume()
	{
		bpaused = false;
	}
	void reset();

	bool paused()
	{
		return bpaused;
	}

	void setCount(unsigned n)
	{
		if (count > n)
		{
			for (unsigned i = n; i < count; ++i)
			{
				delete children[i];
			}
		}
		children.resize(n);
		if (count < n)
		{
			for (unsigned i = count; i < n; ++i)
			{
				children[i]= new Particle;
			}
		}

	}

	void advance()
	{
		if (!bpaused)
		{

			for (unsigned i = 0; i < children.size(); ++i)
			{
				//children[i]->x += Random(0.0, 0.01);
				//children[i]->y += Random(0.0, 0.001);
				children[i]->stage++;
				children[i]->stage = children[i]->stage % (int)(sectors[0] * sectors[1]);
			}

		}
	}

	void setShader (unsigned shader_)
	{
		shaderid = shader_;
		posscaleid = glGetUniformLocation(shaderid, "PosScale");
		sectorsid = glGetUniformLocation(shaderid, "sectors");
		//stageid = glGetUniformLocation (stageid, "stage");
	}

	void drawAll()
	{
	glEnableVertexAttribArray(0);
	glUseProgram (shaderid);
	glBindBuffer (GL_ARRAY_BUFFER, id);
	glBindTexture (GL_TEXTURE_2D, tex.textureid);
	glVertexAttribPointer (0, 4, GL_FLOAT, GL_TRUE, 0, nullptr);
	extern math::mat3 projectionMatrix_g;

	for (unsigned i = 0; i < children.size(); ++i)
	{
		static float PosScaleOut [4];
		PosScaleOut[0] = children[i]->x;
		PosScaleOut[1] = children[i]->y;
		PosScaleOut[2] = children[i]->scalex;
		PosScaleOut[3] = children[i]->scaley;
		glUniform4fv(posscaleid, 1, PosScaleOut);
		sectors[3]=children[i]->stage;
		unsigned count = 0;
		while (sectors[3]>sectors[0]) {sectors[3]-=sectors[0];++count;}
		sectors[3]=count/sectors[0];
		sectors[4]=floor(std::fmod(children[i]->stage,sectors[0]))/sectors[1];

		glUniform4fv (sectorsid, 1, sectors);
		glDrawArrays (GL_TRIANGLES, 0, 24*sizeof(float));
	}


	glBindBuffer (GL_ARRAY_BUFFER, 0);
	glUseProgram (0);

	glDisableVertexAttribArray(0);
	}
};