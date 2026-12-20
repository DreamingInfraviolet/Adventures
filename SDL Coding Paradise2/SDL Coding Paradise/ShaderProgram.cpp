#include "ShaderProgram.h"
#include <algorithm>
GLuint MakeShaderProgram (const char vertpath [], const char fragpath [])
{
	cout << "Making program from "<<vertpath<<", "<<fragpath<<" ...";
	fstream fragfile (fragpath, ios::in |ios::app), vertfile (vertpath, ios::in |ios::app);
	if (!vertfile)
	{
		cout << "\nCould not open " << vertpath<<"!\n";
		return 0;
	}
	if (!fragfile)
	{
		cout << "\nCould not open " << fragpath<<"!\n";
		return 0;
	}
	const GLint fragsize = fragfile.tellg(), vertsize = vertfile.tellg();

	string vertstr, fragstr, temp;
	while (getline (vertfile, temp))
		vertstr+=temp+"\n";
	while (getline (fragfile, temp))
		fragstr+=temp+"\n";
	fragfile.close();
	vertfile.close();
	GLuint frag = glCreateShader (GL_FRAGMENT_SHADER);
	GLuint vert = glCreateShader (GL_VERTEX_SHADER);
	const char* fragPointer = fragstr.c_str();
	const char* vertPointer = vertstr.c_str();

	glShaderSource(frag, 1, &fragPointer, NULL);
	glShaderSource(vert, 1, &vertPointer, NULL);
	GLsizei logLength;
	GLint result;
	glCompileShader (frag);
	glGetShaderiv(frag, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderiv(frag, GL_INFO_LOG_LENGTH, &logLength);
		char* fragmentShaderErrorMessage = new char [logLength];
		glGetShaderInfoLog(frag, logLength, NULL, fragmentShaderErrorMessage);
		cout << "\nError loading vertex shader: "<<fragmentShaderErrorMessage;
		delete [] fragmentShaderErrorMessage;
		return 0;
	}

	glCompileShader (vert);
	glGetShaderiv(vert, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderiv(vert, GL_INFO_LOG_LENGTH, &logLength);
		char* vertexShaderErrorMessage = new char[logLength];
		glGetShaderInfoLog(vert, logLength, NULL, vertexShaderErrorMessage);
		cout << "\nError loading vertex shader: "<< vertexShaderErrorMessage;
		delete [] vertexShaderErrorMessage;
		return 0;
	}
	GLuint prog = glCreateProgram();
	glAttachShader (prog, frag);
	glAttachShader (prog, vert);
	glLinkProgram (prog);
	glDeleteShader (frag);
	glDeleteShader (vert);
	glGetProgramiv(prog, GL_LINK_STATUS, &result);
	if (!result)
	{
	glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &logLength);
	char* ProgramErrorMessage = new char [std::max(logLength, int(1))];
	glGetProgramInfoLog(prog, logLength, NULL, &ProgramErrorMessage[0]);
	ProgramErrorMessage;
	delete [] ProgramErrorMessage;
	return 0;
	}

		{
	  GLint valstatus;
	  glValidateProgram (prog);
	  glGetProgramiv (prog, GL_VALIDATE_STATUS, &valstatus);
	  if (!valstatus)
	  {
	  GLint length;
	  glGetProgramiv (prog, GL_INFO_LOG_LENGTH, &length);
	  char* log = new char [length];
	  glGetProgramInfoLog (prog, length, NULL, log);
	  cout <<"Error validating program:"<< log<<"\n";
	  delete [] log;
	  }
	  }
 
	cout << "done.\n";
	return prog;
}
