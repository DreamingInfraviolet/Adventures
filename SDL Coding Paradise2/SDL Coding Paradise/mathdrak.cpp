#include "mathdrak.h"

	glm::mat3 rotationMat2D (float angle)
	{
		glm::mat3 mat;
		angle = -angle; //Clockwise!
		float sinA = sin(angle);
		float cosA = cos (angle);
		mat [0][0] =  cosA;
		mat [0][1] = -sinA;
		mat [0][2] = 0;
		mat [1][0] =  sinA;
		mat [1][1] =  cosA;
		mat [1][2] = 0;
		mat [2][0] = 0;
		mat [2][1] = 0;
		mat [2][2] = 1;
		return mat;
	}