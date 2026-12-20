module opengl;
import derelict.opengl3.gl3; 
import derelict.sdl2.sdl; 

class OpenGL
{
private:
	SDL_GLContext glContext;
public:
	bool initialise(SDL_Window* window)
	{
		SDL_GL_SetAttribute(SDL_GL_RED_SIZE,8);
		SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE,8);
		SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,8);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
		SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1);

		glContext = SDL_GL_CreateContext(window);

		glClearColor(0,1,0,0);

		glEnable(GL_FRAMEBUFFER_SRGB);

		return true;
	}
	
	void shutdown()
	{
		SDL_GL_DeleteContext(glContext);
	}
}