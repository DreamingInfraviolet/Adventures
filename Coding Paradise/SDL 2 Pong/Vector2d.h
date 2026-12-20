#pragma once

class Vector2d
{
	public:
	double x, y;
	
	Vector2d ();
	Vector2d (double x_, double y_);
	Vector2d operator + (Vector2d a);
	Vector2d operator + (double a);
	Vector2d operator - (Vector2d a);
	Vector2d operator - (double a);
	Vector2d operator * (Vector2d a);
	Vector2d operator * (double a);
	Vector2d operator / (double a);
	void normalise ();
	double length ();
	double lengthSquared ();
};