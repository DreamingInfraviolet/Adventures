#include <math.h>
#include <iostream>
#include "MathDrak.h"

using namespace std;

int main ()
{
//Generate a unit vector based on angle.

double x,y;
for (int angle = 0; angle <= 359; angle++)
{

while (angle >= 360) angle -= 360;

if (angle == 0) {x = 1; y = 0;}
else if (angle == 90) {x =0; y = 1;}
else if (angle == 180) {x=-1; y = 0;}
else if (angle == 270) {x=0; y = -1;}
else
{
x = cosine(angle);
y = sine(angle);
}

double distance = sqrt(x*x+y*y);
cout << angle << ": " << x << ' ' << y<< ' ' << distance<<'\n';
}

return 0;
}