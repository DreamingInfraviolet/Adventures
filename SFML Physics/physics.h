#pragma once
class Circle;
class Intersection
{
public:
	math::vec2 position;
	bool intersects;
	Intersection()
	{
		intersects = false;
	}
};

class CircleCircleIntersection
{
public:
	math::vec2 p1;
	math::vec2 p2;
	bool intersects;
	float parameter;
	CircleCircleIntersection()
	{
		intersects = false;
		parameter = 0;
	}
};

float findDistance(math::vec2 p1, math::vec2 p2);

float findDistanceSquared(math::vec2 p1, math::vec2 p2);
Intersection checkIntersection(const Circle& c1, const Circle& c2);
//Returns the position of touch, and the parameter (as a velocity multiplier)
CircleCircleIntersection predictFutureIntersectionCurcleCircle(const Circle& c1, const Circle& c2);