module display;
import derelict.opengl3.gl3; 
import derelict.sdl2.sdl; 
import opengl;

class Display
{
private:
	SDL_Window* window=null;
	OpenGL openGL=null;
public:
	bool run=true;

	bool initialise(int width, int height)
	{
		DerelictSDL2.load();
		DerelictGL3.load();

		window = SDL_CreateWindow("SDL2 OpenGL Example", 400, 100, width, height, SDL_WINDOW_SHOWN|SDL_WINDOW_OPENGL);
		openGL = new OpenGL();

		 if (!window)
			return false;
		if (!openGL.initialise(window))
			return false;

		return true;
	}
	void shutdown()
	{
		openGL.shutdown();
		SDL_DestroyWindow(window);
	}
	void frame()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		SDL_GL_SwapWindow(window);
	}
}