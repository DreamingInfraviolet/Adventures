#include	<iostream>
#include    <string>
#include    <vector>

using namespace std;

const int MAX_LINE_SIZE = 90;


void print (string text)
{
	
	for (unsigned i = 0; i < text.size(); i+=MAX_LINE_SIZE)
	{
		int spacePos = i;
		while (text[spacePos]	!= ' ' && spacePos!=0) spacePos--;
		text[spacePos] = '\n';
	}
	
	cout <<	text;
	
}

class Character
{
	unsigned age;
	
};



int main ()
{
	
}