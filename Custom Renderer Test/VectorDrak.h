  #ifndef VECTORDRAK
  #define VECTORDRAK
  
  
  
  #include <math.h>
 #include "MathDrak.h"
  
  struct Vertice
  {
  long double a [3]; //Vertice coord.

  //Constructor:
  Vertice (long double k1, long double k2, long double k3)
	{
	a [0] = k1;
	a [1] = k2;
	a [2] = k3;
	}
  
  //Overloads:

     Vertice operator + (Vertice param) {
  Vertice temp (0, 0, 0);
  temp.a[0] += param.a[0];
  temp.a[1] += param.a[1];
  temp.a[2] += param.a[2];
  return temp;
  }

     Vertice operator - (Vertice param)
  {
  Vertice temp (0, 0, 0);
  temp.a[0] -= param.a[0];
  temp.a[1] -= param.a[1];
  temp.a[2] -= param.a[2];
  return temp;
  }

     Vertice operator * (Vertice param)
  {
  Vertice temp (0, 0, 0);
  temp.a[0] = temp.a[0] * param.a[0];
  temp.a[1] = temp.a[1] * param.a[1];
  temp.a[2] = temp.a[2] * param.a[2];
  return temp;
  }

     Vertice operator / (Vertice param)
  {
  Vertice temp (0, 0, 0);
  temp.a[0] = temp.a[0] / param.a[0];
  temp.a[1] = temp.a[1] / param.a[1];
  temp.a[2] = temp.a[2] / param.a[2];
  return temp;
  }

  };

  struct Triangle
  {
  //Vertices:
  long double a [3];
  long double b [3];
  long double c [3];
  
  //Constructor:
  Triangle (long double k1, long double k2, long double k3, long double l1, long double l2, long double l3, long double m1, long double m2, long double m3)
	{
		a[0] = k1; a[1] = k2; a[2] = k3; b[0] = l1; b[1] = l2; b[2] = l3; c[0] = m1; c[1] = m2; c[2] = m3; //Init vertices.
	}
  

  Triangle operator + (Triangle param) {
  Triangle temp (0, 0, 0, 0, 0, 0, 0, 0, 0);
  temp.a[0] += param.a[0];
  temp.a[1] += param.a[1];
  temp.a[2] += param.a[2];

  temp.b[0] += param.b[0];
  temp.b[1] += param.b[1];
  temp.b[2] += param.b[2];

  temp.c[0] += param.c[0];
  temp.c[1] += param.c[1];
  temp.c[2] += param.c[2];
 
return temp;
  }
  Triangle operator - (Triangle param) {
  Triangle temp (0, 0, 0, 0, 0, 0, 0, 0, 0);
  temp.a[0] -= param.a[0];
  temp.a[1] -= param.a[1];
  temp.a[2] -= param.a[2];

  temp.b[0] -= param.b[0];
  temp.b[1] -= param.b[1];
  temp.b[2] -= param.b[2];

  temp.c[0] -= param.c[0];
  temp.c[1] -= param.c[1];
  temp.c[2] -= param.c[2];
 
return temp;
  }
  Triangle operator * (Triangle param) {
  Triangle temp (0, 0, 0, 0, 0, 0, 0, 0, 0);
  temp.a[0] *= param.a[0];
  temp.a[1] *= param.a[1];
  temp.a[2] *= param.a[2];

  temp.b[0] *= param.b[0];
  temp.b[1] *= param.b[1];
  temp.b[2] *= param.b[2];

  temp.c[0] *= param.c[0];
  temp.c[1] *= param.c[1];
  temp.c[2] *= param.c[2];

return temp;
  }
  Triangle operator / (Triangle param) {
  Triangle temp (0, 0, 0, 0, 0, 0, 0, 0, 0);
  temp.a[0] /= param.a[0];
  temp.a[1] /= param.a[1];
  temp.a[2] /= param.a[2];

  temp.b[0] /= param.b[0];
  temp.b[1] /= param.b[1];
  temp.b[2] /= param.b[2];

  temp.c[0] /= param.c[0];
  temp.c[1] /= param.c[1];
  temp.c[2] /= param.c[2];
 
return temp;
  }
  };

  struct Ray

  {
  //Constructor:
  public:

  double a[3];
  double direction[3];

  Ray (long double x, long double y, long double z, long double x_, long double y_, long double z_ /*,bool DirVSCoord = true*/) //, bool DirVSCoord = true Direction give vs 2 coord given (true/false).
  {

  a[0] = x; a[1] = y; a[2] = z;
  /*
if (DirVSCoord == false) //If two coordinates.
{
//Turns into direction, taking into account 0 values.
{
long double temp [3];
temp [1] = x_ - x;
temp [0] = y_ - y;
temp [2] = z_ - z;

if (temp [0] != 0 || temp [1] != 0) direction [0] = tangent ((temp [0])/(temp [1]));
else {direction [1] = 0; direction [0] = 0;}
if (temp [1] != 0 || temp [2] != 0) direction [1] = tangent ((temp [2])/(temp [1]));
else {direction [2] = 0; direction [0] = 0;}
if (temp [1] != 0 || temp [0] != 0) direction [2] = tangent ((temp [1])/(temp [0]));
else {direction [2] = 0; direction [0] = 0;}
}
}

else   //If a direction given.
*/
{
direction [0] = x_;
direction [1] = y_;
direction [2] = z_;

}

  }

  };

  #endif