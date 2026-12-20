#pragma once
#include <iostream>
#include "GL/glew.h"
#include "SOIL.h"
#include <fstream>
#include <string>

using namespace std;

GLuint MakeShaderProgram (const char vertpath [], const char fragpath []);