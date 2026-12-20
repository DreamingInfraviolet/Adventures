#include "texture2d.h"
#include "util.h"
#include "fileio.h"

Texture2D::Texture2D()
{
	mData = 0;
	clear();
}

Texture2D::Texture2D(const char* file)
{
	mData = 0;
	clear();
	loadFromFile(file);
}

Texture2D::Texture2D(int width, int height, int components, char* data)
{
	mData = 0;
	clear();
}

Texture2D::~Texture2D()
{
	clear();
}

bool Texture2D::inCPU()
{
	return mInCPU;
}

bool Texture2D::loadFromFile(const char* path)
{
	clear();

	if (toLowerCase(FileIO::getFileExtension(path)) != "bmp")
		return false;

	std::fstream file(path, std::ios::in | std::ios::ate | std::ios::binary);
	size_t fileSize = (size_t)file.tellg();
	file.seekg(0);

	unsigned char header[54];
	file.read((char*)&header, 54);

	if (*(short*)&header[0] != 19778)
		return false;

	unsigned dataPos;

	dataPos = *(unsigned*)&(header[0x0A]);
	mDataSize = *(unsigned*)&(header[0x22]);
	mWidth = *(unsigned*)&(header[0x12]);
	mHeight = *(unsigned*)&(header[0x16]);

	//If malformed, guess:
	if (mDataSize == 0)
		mDataSize = mWidth*mHeight * 3;
	if (dataPos == 0) dataPos = 54;

	mNoOfComponents = mDataSize / (mWidth*mHeight);
	file.seekg(dataPos);

	mData = new unsigned char[mDataSize];
	file.read((char*)mData, mDataSize);
	file.close();

	mInCPU = true;

	return true;
}

bool Texture2D::saveToFile(const char* file)
{
	return false;
}

unsigned char* Texture2D::getData()
{
	return mData;
}

int Texture2D::getDataLength()
{
	return mDataSize;
}

void Texture2D::clear()
{
	if (mData)
		delete[] mData;
	mWidth = mHeight = mNoOfComponents = 0;
	mData = NULL;
	mInCPU = false;
}
