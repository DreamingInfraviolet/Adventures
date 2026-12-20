#include "trianglemesh.h"
#include "vmfheader.h"
#include "immediateio.h"
#include <fstream>

TriangleMesh::TriangleMesh() : m_inCPU(0),  m_vertexCount(0), m_indexCount(0){}

TriangleMesh::TriangleMesh(const char *path) : m_inCPU(0), m_vertexCount(0), m_indexCount(0)
{
	load(path);
}

TriangleMesh::~TriangleMesh()
{
	clear();
}

bool TriangleMesh::load(const char *path)
{
	std::string fileLocation = path;

	Inform(std::string("Loading object: \"") + fileLocation + "\"");

	std::ifstream modelFile(fileLocation, std::ios::binary);
	modelFile.seekg(0);

	if (modelFile.fail())
	{
		Warning(std::string("Could not open \"") + fileLocation + "\"!\n" + strerror(errno));
		return false;
	}

	//Read in header
	VMFHeader header;
	modelFile.read(reinterpret_cast<char*>(&header), sizeof(header));

	m_vertexCount = header.vertCount;
	m_indexCount = header.indexCount;

	m_vertices.clear();
	m_indices.clear();
	m_inCPU = false;

	//Fill vectors from file:
	if (header.vertCount > 0)
	{
		m_vertices.resize(header.vertCount);
		modelFile.read(reinterpret_cast<char*>(&m_vertices[0]), header.vertCount*sizeof(m_vertices[0]));
	}
	if (header.indexCount > 0)
	{
		m_indices.resize(header.indexCount);
		modelFile.read(reinterpret_cast<char*>(&m_indices[0]), header.indexCount*sizeof(ElementIndexType));
	}
	//

	m_inCPU = true;
	return true;
}

void TriangleMesh::clear()
{
	m_vertices.clear();
	m_indices.clear();
	m_inCPU = false;
}