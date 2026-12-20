#pragma once

class Texture2D
{
protected:
	unsigned char* mData;
	unsigned mDataSize;
	int mHeight;
	int mWidth;
	int mNoOfComponents;
	bool mInCPU;

public:

	enum class TextureType { DIFFUSE, NORMAL, SPECULAR, DEPTH };

	Texture2D();
	Texture2D(const char* file);
	Texture2D(int width, int height, int components, char* data);
	~Texture2D();

	bool inCPU();

	bool loadFromFile(const char* file);
	bool saveToFile(const char* file);

	unsigned char* getData();
	int getDataLength();

	virtual void clear();
};