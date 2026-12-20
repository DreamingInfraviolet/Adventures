#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <sstream>

using namespace std;

vector<string> loadFile (const char name [])
{
	fstream file (name, ios::in);
	if (!file)
	{
		cout <<	"Could not open "	<< name;
		return vector<string>(0);
	}
	
	string temp;
	vector<string> output;
	
	while (getline(file,temp))
	{
		output.push_back (temp);
	}
	
	file.close();
	return output;
}

vector< long> PopulateVector (const string& line, unsigned n)
{
	unsigned spacePos = 0;
	
	vector<long long> output;
	
	for (unsigned i = 0; i < line.size() && n != 0; i++)
	{
		unsigned nextSpacePos = line.find(' ', spacePos+1);
		if (nextSpacePos == string::npos) nextSpacePos = line.size();
		output.push_back (atol(line.substr(spacePos, nextSpacePos).c_str()));
		spacePos = nextSpacePos;
		n--;
	}
	
	return output;
}

bool SortVecAscending (const long& a, const long& b)
{
if (a < b) return true;
return false;
}

bool SortVecDescending (const long& a, const long& b)
{
if (a > b) return true;
return false;
}


int main ()
{

	vector<string> input = loadFile ("1.in");
	fstream output ("1.out", ios::out | ios::trunc);
	/*
	Parse file.
	For each test case:
		Order first vector from least to mose.
		Order second vector from most to least.
		Do the dot product.
		XD
	*/
		
	unsigned T = atoi (input[0].c_str());


		for (unsigned i = 0; i < T*3; i+=3)
		{
			unsigned n = atoi (input[i+1].c_str());
			
			vector< long> vec1 (n), vec2(n);
			vec1 = PopulateVector (input[i+2], n);
			vec2 = PopulateVector (input[i+3], n);
			
sort (vec1.begin(), vec1.end(), SortVecAscending);
sort (vec2.begin(), vec2.end(), SortVecDescending);


long dotProduct = 0;

for (unsigned j = 0; j < n; ++j)
{
dotProduct += vec1[j]*vec2[j];
}

output <<  "Case #" << i/3 +1<<": " << dotProduct << '\n';
		}
		outpu.close();
		cout <<	"DONE!";
}