module shader;
import derelict.opengl3.gl3;
import filesystem;
import io;

uint loadShaderProgram(string path, int type)
in
{
	assert(type==GL_FRAGMENT_SHADER||type==GL_VERTEX_SHADER);
}
body
{
	InformOut("Loading shader " ~ path);

	uint shader = glCreateShader(type);

	string sourceImm = loadString(path);
	const (char[]) source = sourceImm.dup;
	if (!source.length)
	{
		glDeleteShader(shader);
		return -1;
	}

	int sourceLen = source.length;
	glShaderSource(shader, 1, &source, &sourceLen);

	int status;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
	if (status!=GL_TRUE)
	{
		int logLength;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
		const char log [] = new const char [logLength];
		glGetShaderInfoLog(shader, logLength, 0, &log);
		ErrorOut ("Could not compile shader: " ~ log.idup);
		glDeleteShader(shader);
		return -1;
	}

	return shader;
}

int initialiseShaders ()
{
return 0;
}