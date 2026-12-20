#include "stdafx.h"
#include "physics.h"
#include "Circle.h"
#pragma once


float findDistance(math::vec2 p1, math::vec2 p2)
{
	float dx = p2.x - p1.x;
	float dy = p2.y - p1.y;
	return sqrt(dx*dx + dy*dy);
}

float findDistanceSquared(math::vec2 p1, math::vec2 p2)
{
	float dx = p2.x - p1.x;
	float dy = p2.y - p1.y;
	return dx*dx + dy*dy;
}

Intersection checkIntersection(const Circle& c1, const Circle& c2)
{
	Intersection out;
	if (c1.getPos() == c2.getPos())
	{
		out.intersects = true;
		out.position = c1.getPos();
		return out;
	}

	float distance = findDistance(c1.getPos(), c2.getPos());
	if (distance > c1.getRadius() + c2.getRadius())
	{
		out.intersects = false;
	}
	else
	{
		out.intersects = true;
		float parameter = (distance - c2.getRadius()) + ((c1.getRadius() + c2.getRadius() - distance) / 2);
		parameter /= distance;
		out.position = c1.getPos() + (c2.getPos() - c1.getPos())* parameter;
	}

	return out;
}

//Returns the position of touch, and the parameter (as a velocity multiplier)
CircleCircleIntersection predictFutureIntersectionCurcleCircle(const Circle& c1, const Circle& c2)
{
	CircleCircleIntersection out;
	math::vec2 cPos[2] = { c1.getPos(), c2.getPos() };
	math::vec2 cVec[2] = { c1.getVelocity(), c2.getVelocity() };

	float D2x = cVec[0].x - cVec[1].x;
	float D2y = cVec[0].y - cVec[1].y;

	float twoA = (D2x*D2x + D2y*D2y) * 2;
	if (twoA == 0) return out; //Don't touch

	float D1x = cPos[0].x - cPos[1].x;
	float D1y = cPos[0].y - cPos[1].y;
	float desiredDistance = c1.getRadius() + c2.getRadius();

	float minusB = -2 * (D1x*D2x + D1y*D2y);
	float c = D1x*D1x + D1y*D1y - desiredDistance*desiredDistance;

	float rootTerm = minusB*minusB - 2 * twoA*c;
	if (rootTerm < 0) //Don't touch
	{
		return out;
	}

	rootTerm = sqrt(rootTerm);

	float result1 = (minusB + rootTerm) / twoA;
	float result2 = (minusB - rootTerm) / twoA;

	if (result1 < 0)
	{
		if (result2 < 0)
		{
			return out;
		}
		else
		{
			out.parameter = result2;
		}
	}
	else if (result2 < 0)
	{
		out.parameter = result1;
	}
	else out.parameter = result1 < result2 ? result1 : result2;

	//If we got this far, we will intersect. Now just find the position.
	out.intersects = true;
	out.p1 = c1.getPos() + c1.getVelocity()*out.parameter;
	out.p2 = c2.getPos() + c2.getVelocity()*out.parameter;
	return out;
}
