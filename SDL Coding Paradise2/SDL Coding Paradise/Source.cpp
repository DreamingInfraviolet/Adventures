#include <iostream>
#include <SDL.h>
#include "GL/glew.h"
#include "SOIL.h"
#include <SDL_opengl.h>
#include <fstream>
#include <vector>
#include <string>
#include "matrix.h"
#include <vector>

using namespace std;

#include "mathdrak.h"
#include "ShaderProgram.h"
#include "Sprite.h"
#include "SpriteInstance.h"
#include "particleemitter.h"
#include "Texture.h"
#include "rand.h"

math::mat3 projectionMatrix_g;


int main(int argc, char* argv[])
{
  unsigned width = 800, height = 600;

  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *window = NULL;
  window = SDL_CreateWindow ("SDL Paradise", SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_OPENGL| SDL_WINDOW_SHOWN );

  SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 3 );
  SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 1 );
  SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE );

  glHint (GL_POLYGON_SMOOTH_HINT, 4);

  SDL_GLContext glcontext = SDL_GL_CreateContext(window);

  {
	// Initialize GLEW
	glewExperimental = true; // Needed for core profile
	unsigned err =glewInit();
	if (err != GLEW_OK)
	{
		cout<<"Failed to initialize GLEW: "<< glewGetErrorString(err) << "\n";
		return -2;
	}
  }

  if (!GL_TEXTURE_RECTANGLE)
  {
	  cout << "Could not load GL_TEXTURE_RECTANGLE_ARB extension!\n";
  }
  else
	  glEnable(GL_TEXTURE_RECTANGLE);
	  glEnable (GL_BLEND);
	  glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


  //////////////////////////////////////////////////////////////////////////


	projectionMatrix_g.m[0][0]=(float)height/(float)width;

	GLuint VertexArrayID;
	glGenVertexArrays(1, &VertexArrayID);
	glBindVertexArray(VertexArrayID);

	glClearColor (0,0,1,1);
	glViewport (0,0,width,height);
  Sprite sprite ("Game/Test.jpg");
  sprite.addInstance (0,0);
  GLuint shader = MakeShaderProgram ("vertexshader.vert", "fragmentshader.frag");
  sprite.setShader (shader);
  GLuint particleShader = MakeShaderProgram ("particle.vert", "particle.frag");
  ParticleEmitter particles;
  particles.load("particlefire.png");
  particles.setShader(particleShader); 
  particles.setCount (100);
  particles.sectors[0] = 3;
  particles.sectors[1] = 3;

  for (;;)
  {
	glClear(GL_COLOR_BUFFER_BIT);
	//sprite.drawAll();
	particles.drawAll();
	particles.advance();
	SDL_GL_SwapWindow(window);
  }


  //////////////////////////////////////////////////////////////////////////
  SDL_GL_DeleteContext(glcontext);  
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}