#include <iostream>
#include <string>
#include <vector>
#incldue <cctype>
#include "MiscFunctionsDrak.h"

string differentaite (string input, char withRespectTo)
{

eraseChars (input, false, " 	");
for (int i = 0; i <	input.size() i++) input[i] = toLower (input[i]);
	
			for (int i = 0; i < input.size(); i++)
	{
		if (input[i]==withRespectTo)
		{
			
		}
	}
}

int main ()
{
	cout << differentiate ("x^2+3x-2");
}