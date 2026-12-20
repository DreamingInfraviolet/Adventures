#pragma once
#include <vector>
#include "vertex.h"

/**A virtual base class designed to handle basic mesh management, such as loading, uploading to the GPU, etc. Not placable.*/
class TriangleMesh
{
protected:
	std::vector < Vertex3D > m_vertices;
	std::vector < ElementIndexType > m_indices;
	unsigned m_vertexCount, m_indexCount;
	bool m_inCPU;

public:
	/**Initialises internal variables to zero.*/
	TriangleMesh();

	/**
	Loads an object from the corresponding vmf file during construction.
	@param path The path of the original file (.obj, etc.)
	@param loadLocation A combination of Enum::GPU and Enum::CPU to determine where the model data will be stored.
	*/
	TriangleMesh(const char *path);

	virtual ~TriangleMesh();

	/**
	Loads a model from a file into the CPU. Shouldn't call directly.
	@param path The path of the original file (.obj, etc.)
	*/
	bool load(const char *path);

	//More low level:
	///Clears the model information from the CPU.
	void clear();
};