#include <iostream>
#include <vector>
#include <math.h>
#include <string>
#include <sstream>

using namespace std;

class Vector2D
{
public:
double x, y;

Vector2D (double x_, double y_) : x(x_), y(y_) {}
Vector2D () : x(0.0), y(0.0) {}
};


string to_string (double num)
{
ostringstream tempOst;
tempOst<<num;
return tempOst.str();
}

int main ()
{
vector<Vector2D> points;

points.push_back (Vector2D(0,2));
points.push_back (Vector2D(1,-3));
points.push_back (Vector2D(2,-1));
points.push_back (Vector2D(3,-6));
points.push_back (Vector2D(4,-5));
points.push_back (Vector2D(5,-10));
points.push_back (Vector2D(6,-5));
points.push_back (Vector2D(7,-3));
points.push_back (Vector2D(8,2));

string output;

//Now get the answer for x
double x = 3;
double finalValue = 0;

for (int j = 0; j < points.size(); j++)
{
output += "(";

double bottomDivision = 1;

for (int k = 0; k < points.size(); k++)
{
if (j==k) 
{
	
	continue;
}
//Handle top multiplication:
output += "(x-" + to_string (points[k].x) + ")";
if (k != points.size()-1)
{
	if (j == points.size()-1 && k == points.size()-2) continue;
	output+="*";
}

bottomDivision *= (points[j].x-points[k].x);
}

output += ")";

//Handle bottom division:

bottomDivision *= 1.0/points[j].y;

output +="/("+to_string (bottomDivision)+")";

if (j!= points.size()-1)
	output += " + ";

}

cout << output;

}