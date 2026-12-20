#ifndef VECTORDRAK
#define VECTORDRAK


#include "SDL/SDL.h"
#include <string>
#include <math.h>
#include "MathDrak.h"


using namespace std;

typedef unsigned int Uint;



struct Vertex2D
{
	int x, y;					// Vertice coord.

	// Constructor:
	  Vertex2D(int k1, int k2)
	{
		x = k1;
		y = k2;
	}

	// Overloads:

	Vertex2D operator +(Vertex2D param)
	{
		Vertex2D temp(0, 0);
		temp.x = x + param.x;
		temp.y = x + param.y;

		return temp;
	}


	Vertex2D operator -(Vertex2D param)
	{
		Vertex2D temp(0, 0);
		temp.x = x - param.x;
		temp.y = x - param.y;

		return temp;
	}

	Vertex2D operator *(Vertex2D param)
	{
		Vertex2D temp(0, 0);
		temp.x = x * param.x;
		temp.y = x * param.y;

		return temp;
	}

	Vertex2D operator /(Vertex2D param)
	{
		Vertex2D temp(0, 0);
		temp.x = x / param.x;
		temp.y = x / param.y;

		return temp;
	}


};

struct Vertex3D
{
	double x, y, z;				// Vertice coord.

	// Constructor:
	  Vertex3D(double k1, double k2, double k3)
	{
		x = k1;
		y = k2;
		z = k3;
	}

	// Overloads:

	Vertex3D operator +(Vertex3D param)
	{
		Vertex3D temp(0, 0, 0);
		temp.x = x + param.x;
		temp.y = y + param.y;
		temp.z = z + param.z;
		return temp;
	}

	Vertex3D operator -(Vertex3D param)
	{
		Vertex3D temp(0, 0, 0);
		temp.x = x - param.x;
		temp.y = y - param.y;
		temp.z = z - param.z;
		return temp;
	}

	Vertex3D operator *(Vertex3D param)
	{
		Vertex3D temp(0, 0, 0);
		temp.x = x * param.x;
		temp.y = y * param.y;
		temp.z = z * param.z;
		return temp;
	}

	Vertex3D operator /(Vertex3D param)
	{
		Vertex3D temp(0, 0, 0);
		temp.x = x / param.x;
		temp.y = y / param.y;
		temp.z = z / param.z;
		return temp;
	}



};

struct Triangle3D
{
	// Vertices:
	double a[3];
	double b[3];
	double c[3];

	// Constructor:
	  Triangle3D(double k1, double k2, double k3, double l1, double l2,
				 double l3, long double m1, double m2, double m3)
	{
		a[0] = k1;
		a[1] = k2;
		a[2] = k3;
		b[0] = l1;
		b[1] = l2;
		b[2] = l3;
		c[0] = m1;
		c[1] = m2;
		c[2] = m3;				// Init vertices.
	}


	Triangle3D operator +(Triangle3D param)
	{
		Triangle3D temp(0, 0, 0, 0, 0, 0, 0, 0, 0);
		temp.a[0] = a[0] + param.a[0];
		temp.a[1] = a[1] + param.a[1];
		temp.a[2] = a[2] + param.a[2];

		temp.b[0] = b[0] + param.b[0];
		temp.b[1] = b[1] + param.b[1];
		temp.b[2] = b[2] + param.b[2];

		temp.c[0] = c[0] + param.c[0];
		temp.c[1] = c[1] + param.c[1];
		temp.c[2] = c[2] + param.c[2];

		return temp;
	}
	Triangle3D operator -(Triangle3D param)
	{
		Triangle3D temp(0, 0, 0, 0, 0, 0, 0, 0, 0);
		temp.a[0] = a[0] - param.a[0];
		temp.a[1] = a[1] - param.a[1];
		temp.a[2] = a[2] - param.a[2];

		temp.b[0] = b[0] - param.b[0];
		temp.b[1] = b[1] - param.b[1];
		temp.b[2] = b[2] - param.b[2];

		temp.c[0] = c[0] - param.c[0];
		temp.c[1] = c[1] - param.c[1];
		temp.c[2] = c[2] - param.c[2];

		return temp;
	}
	Triangle3D operator *(Triangle3D param)
	{
		Triangle3D temp(0, 0, 0, 0, 0, 0, 0, 0, 0);
		temp.a[0] = a[0] * param.a[0];
		temp.a[1] = a[1] * param.a[1];
		temp.a[2] = a[2] * param.a[2];

		temp.b[0] = b[0] * param.b[0];
		temp.b[1] = b[1] * param.b[1];
		temp.b[2] = b[2] * param.b[2];

		temp.c[0] = c[0] * param.c[0];
		temp.c[1] = c[1] * param.c[1];
		temp.c[2] = c[2] * param.c[2];

		return temp;
	}
	Triangle3D operator /(Triangle3D param)
	{
		Triangle3D temp(0, 0, 0, 0, 0, 0, 0, 0, 0);
		temp.a[0] = a[0] / param.a[0];
		temp.a[1] = a[1] / param.a[1];
		temp.a[2] = a[2] / param.a[2];

		temp.b[0] = b[0] / param.b[0];
		temp.b[1] = b[1] / param.b[1];
		temp.b[2] = b[2] / param.b[2];

		temp.c[0] = c[0] / param.c[0];
		temp.c[1] = c[1] / param.c[1];
		temp.c[2] = c[2] / param.c[2];

		return temp;
	}
};






struct Triangle2D
{
	// Vertices:
	typeTri x1, y1, x2, y2, x3, y3;

	// Constructor:
	  Triangle2D(typeTri k1, typeTri k2, typeTri l1, typeTri l2, double m1,
				 double m2)
	{
		x1 = k1;
		y1 = k2;
		x2 = l1;
		y2 = l2;
		x3 = m1;
		y3 = m2;				// Init vertices.
	}


	Triangle2D operator +(Triangle2D param)
	{
		Triangle2D temp(0, 0, 0, 0, 0, 0);
		temp.x1 = x1 + param.x1;
		temp.y1 = y1 + param.y1;

		temp.x2 = x2 + param.x2;
		temp.y2 = y2 + param.y2;

		temp.x3 = x3 + param.x3;
		temp.y3 = y3 + param.y3;

		return temp;
	}


	Triangle2D operator -(Triangle2D param)
	{
		Triangle2D temp(0, 0, 0, 0, 0, 0);
		temp.x1 = x1 - param.x1;
		temp.y1 = y1 - param.y1;

		temp.x2 = x2 - param.x2;
		temp.y2 = y2 - param.y2;

		temp.x3 = x3 - param.x3;
		temp.y3 = y3 - param.y3;

		return temp;
	}


	Triangle2D operator *(Triangle2D param)
	{
		Triangle2D temp(0, 0, 0, 0, 0, 0);
		temp.x1 = x1 * param.x1;
		temp.y1 = y1 * param.y1;

		temp.x2 = x2 * param.x2;
		temp.y2 = y2 * param.y2;

		temp.x3 = x3 * param.x3;
		temp.y3 = y3 * param.y3;

		return temp;
	}

	Triangle2D operator /(Triangle2D param)
	{
		Triangle2D temp(0, 0, 0, 0, 0, 0);
		temp.x1 = x1 / param.x1;
		temp.y1 = y1 / param.y1;

		temp.x2 = x2 / param.x2;
		temp.y2 = y2 / param.y2;

		temp.x3 = x3 / param.x3;
		temp.y3 = y3 / param.y3;

		return temp;
	}

};







struct Ray
{
	// Constructor:
  public:

	double x, y, z;
	double direction[3];

	  Ray(double x, double y, double z, double x_, double y_, double z_)
	{

		{
			direction[0] = x_;
			direction[1] = y_;
			direction[2] = z_;

		}

	}


};


class Line
{
  public:
	double x1, y1, x2, y2;

	  Line(double x1_, double y1_, double x2_, double y2_)
	{
		x1 = x1_;
		x2 = x2_;
		y1 = y1_;
		y2 = y2_;
	}

	Line operator +(Line param)
	{
		Line temp(0, 0, 0, 0);
		temp.x1 = x1 + param.x1;
		temp.x2 = x2 + param.x2;
		temp.y1 = y1 + param.y1;
		temp.y2 = y1 + param.y2;
		return temp;
	}

	Line operator -(Line param)
	{
		Line temp(0, 0, 0, 0);
		temp.x1 = x1 - param.x1;
		temp.x2 = x2 - param.x2;
		temp.y1 = y1 - param.y1;
		temp.y2 = y1 - param.y2;
		return temp;
	}

	Line operator *(Line param)
	{
		Line temp(0, 0, 0, 0);
		temp.x1 = x1 * param.x1;
		temp.x2 = x2 * param.x2;
		temp.y1 = y1 * param.y1;
		temp.y2 = y1 * param.y2;
		return temp;
	}


	Line operator /(Line param)
	{
		Line temp(0, 0, 0, 0);
		temp.x1 = x1 / param.x1;
		temp.x2 = x2 / param.x2;
		temp.y1 = y1 / param.y1;
		temp.y2 = y1 / param.y2;
		return temp;
	}

};

class Vector
{
  public:
	double x, y;

	  Vector(double x_, double y_)
	{
		x = x_;
		y = y_;
	}

	Vector operator +(Vector param)
	{
		Vector temp(0, 0);
		temp.x = x + param.x;
		temp.y = y + param.y;
		return temp;
	}

	Vector operator -(Vector param)
	{
		Vector temp(0, 0);
		temp.x = x - param.x;
		temp.y = y - param.y;
		return temp;
	}

	Vector operator *(Vector param)
	{
		Vector temp(0, 0);
		temp.x = x * param.x;
		temp.y = 1 * param.y;
		return temp;
	}


	Vector operator / (Vector param)
	{
		Vector temp(0, 0);
		temp.x = x / param.x;
		temp.y = y / param.y;
		return temp;
	}

template <class T>
	Vector operator +(T param)
	{
		Vector temp(0, 0);
		temp.x = x + param;
		temp.y = y + param;
		return temp;
	}

template <class T>
	Vector operator -(T param)
	{
		Vector temp(0, 0);
		temp.x = x - param;
		temp.y = y - param;
		return temp;
	}

template <class T>
	Vector operator *(T param)
	{
		Vector temp(0, 0);
		temp.x = x * param;
		temp.y = 1 * param;
		return temp;
	}

template <class T>
	Vector operator / (T param)
	{
		Vector temp(0, 0);
		temp.x = x / param;
		temp.y = y / param;
		return temp;
	}






	Vector operator +=(Vector param)
	{
		x = x + param.x;
		y = y + param.y;
	}

	Vector operator -=(Vector param)
	{
		x = x - param.x;
		y = y - param.y;
	}

	Vector operator *=(Vector param)
	{
		x = x * param.x;
		y = 1 * param.y;
	}


	Vector operator /= (Vector param)
	{
		x = x / param.x;
		y = y / param.y;
	}

template <class T>
Vector	operator +=(T param)
	{
		x = x + param;
		y = y + param;
	}

template <class T>
Vector	operator -=(T param)
	{
		x = x - param;
		y = y - param;
	}

template <class T>
Vector	operator *=(T param)
	{
		x = x * param;
		y = 1 * param;
	}

template <class T>
Vector	operator /= (T param)
	{
		x = x / param;
		y = y / param;
	}


  Vector operator =(Vector param)
	{
		x = param.x;
		y = param.y;
	}


  bool operator ==(Vector param)
	{
if (x==param.x && y==param.y) return true;
else return false;
	}

  bool operator !=(Vector param)
	{
if (x!=param.x || y!=param.y) return true;
else return false;
	}




};









#endif