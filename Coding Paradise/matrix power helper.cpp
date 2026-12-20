#include <iostream>
#include <math.h>

using namespace std;
int main ()
{
for (double x = 0; x < 9; x++)
{
for (double p = 0; p < 8; p++)
{
cout << pow (x,p);
}
cout << "\n";
}

}