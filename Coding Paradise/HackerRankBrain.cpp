#include <iostream>
#include <vector>


using namespace std;

class Commands 
{
	public:
	char commands  [8] = {'>', '<', '-', '+', ',', '.', '[', ']'};
	unsigned execCount = 0;
	
	bool has (char c)
	{
		bool out = false;
		for (int i = 0; i < 8; ++i)
			if (commands[i]==c)
			{
				out = true;
				break;
			}
		return out;
	}
	
};


int main ()
{
Commands commands;

unsigned charsInInput, linesInProgram;
cin >> charsInInput;
cin >> linesInProgram;

vector<char> input (charsInInput+1);
cin.getline (&input[0], charsInInput+1);

for (unsigned i = 0; i < input.size(); ++i)
	cout << input[i];


}