#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "SDL.h"

using namespace std;

class ImageBMP
{
	public:
	vector <char> data;
	
	void load (char path [])
	{
	fstream image (path, ios::in | ios::binary | ios::app);
	
	if (!image)
	{
		cout <<	"Could not open	"	<< path << '\n';
		return;
	}
	
	unsigned int fileSize = (unsigned) image.tellg();
	
	image.seekg (0);
	
	char header  [54];
	unsigned dataPos;
	unsigned width, height;
	unsigned dataSize; //w*h*3
	
	image.read (header, 54);
	
	dataPos    = *(int*)&(header[0x0A]);
	dataSize  = *(int*)&(header[0x22]);
	width      = *(int*)&(header[0x12]);
	height     = *(int*)&(header[0x16]);
	
	data.clear();
	data.resize (dataSize);
	
	image.seekg (dataPos);
	
	image.read (&data[0], dataSize);
	

	}
};

int main ()
{

	
	
}