#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

string loadFile (string name)
{
	fstream file (name, ios::in | ios::binary | ios::app);
	if (!file)
	{
		cout <<	"Could not open "	<< name;
		return "";
	}
	unsigned size = (unsigned)file.tellg();
	
	file.seekg (0);
	
	string output;
	output.resize (size);
	
	file.read((char*)&output[0], size);
	file.close();
	return output;
}

int main ()
{
	string fileName = "1.in";
	string input = loadFile (fileName);
	cout << input;
	
}