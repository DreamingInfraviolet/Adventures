#pragma once
class Triangle3D
{
public:
	math::vec3 v1;
	math::vec3 v2;
	math::vec3 v3;

Triangle3D(){}
	Triangle3D(const math::vec3& v1_, const math::vec3& v2_, const math::vec3& v3_) : v1(v1_), v2(v2_), v3(v3_) {}
	
	void operator = (const Triangle3D& tri)
	{
		v1=tri.v1;
		v2=tri.v2;
		v3=tri.v3;
	}

	bool operator == (const Triangle3D& tri)
	{
		return (v1==tri.v1&&v2==tri.v2&&v3==tri.v3);
	}

	void clear()
	{
		v1.reset();
		v2.reset();
		v3.reset();
	}
	bool isDegenerate() { return (v1 == v2) && (v2 == v3); }
};

class Triangle2D
{
public:
	math::vec2 v1;
	math::vec2 v2;
	math::vec2 v3;

	Triangle2D(const math::vec2& v1_, const math::vec2& v2_, const math::vec2& v3_) : v1(v1_), v2(v2_), v3(v3_) {}

	void clear()
	{
		v1.reset();
		v2.reset();
		v3.reset();
	}
	bool isDegenerate() { return (v1 == v2) && (v2 == v3); }
};

math::vec3 toBarycentric(const Triangle2D& tri, const math::vec2& p)
{
	float detInv = 1 / ((tri.v1.x - tri.v3.x)*(tri.v2.y - tri.v3.y) - (tri.v2.x - tri.v3.x)*(tri.v1.y - tri.v3.y));
	
	float outCoord1 = ((p.x - tri.v3.x)*(tri.v2.y - tri.v3.y) + (tri.v3.x - tri.v2.x)*(p.y - tri.v3.y))*detInv;
	float outCoord2 = ((p.x - tri.v3.x)*(tri.v3.y - tri.v1.y) + (tri.v1.x - tri.v3.x)*(p.y - tri.v3.y))*detInv;
	float outCoord3 = 1 - outCoord1 - outCoord2;

	return math::vec3(outCoord1, outCoord2, outCoord3);

}
math::vec3 fromBarycentric(const Triangle3D& tri, const math::vec3& p)
{
	return math::vec3(tri.v1.x*p.x + tri.v2.x*p.x + tri.v3.x*p.x,
				tri.v1.y*p.y +tri.v2.y*p.y + tri.v3.y*p.y,
				tri.v1.z*p.z + tri.v2.z*p.z + tri.v3.z*p.z);
}


struct RayIntersectionData
{
	math::vec3 worldPos;
	math::vec3 barycentricPos;
	bool intersects;
	RayIntersectionData(const math::vec3& worldPos_, const math::vec3& barycentricPos_, bool intersects_) :
		worldPos(worldPos_), barycentricPos(barycentricPos_), intersects(intersects_){}
};




//General case:
//Finds the intersection parameter t where the line is rayOrigin+rayDirection*t with the plane going through the three points of
//the triangle. If no intersection, return negative value if NOT VISIBLE. May intersect, but no visible intersection.
float findRayTrianglePlaneIntersectionParameter(const math::vec3& rayOrigin, const math::vec3& rayVector, const Triangle3D& tri, const math::vec3& normal)
{
	//Now, the formula for line/plane intersection:
	float denominator = dot(rayVector, normal);
	if (denominator == 0) //Not single point intersection
	{
		return -1;
	}
	else
		
	{
		float numerator = dot((tri.v1 - rayOrigin), normal);
		return numerator / denominator;
	}
}


RayIntersectionData determineRayTriangleIntersection(const math::vec3& rayOrigin, const math::vec3& rayVector, const Triangle3D& tri)
{
	math::vec3 v1 = tri.v2 - tri.v1;
	math::vec3 v2 = tri.v3 - tri.v1;

	float rayParameter = findRayTrianglePlaneIntersectionParameter(rayOrigin, rayVector, tri, cross(v1, v2));
	if (rayParameter < 0) return RayIntersectionData(emptyVec3, emptyVec3,false); //If behind ray, not intersecting, or line on plane

	math::vec3 worldPos = rayOrigin + rayVector*rayParameter;

	float u, v;
	{
		float v1v2 = dot(v1, v2);
		float v2v2 = dot(v2, v2);
		float v1v1 = dot(v1, v1);
		math::vec3 w = worldPos - tri.v1;
		float wv2 = dot(w, v2);
		float wv1 = dot(w, v1);
		float dInverse = 1.f / (v1v2*v1v2 - v1v1*v2v2);

		u = (v1v2*wv2 - v2v2*wv1) * dInverse;
		v = (v1v2*wv1 - v1v1*wv2) * dInverse;
	}

	if (u < 0 || v < 0 || u + v > 1) return RayIntersectionData(emptyVec3, emptyVec3, false); //Not in triangle.

	return RayIntersectionData(worldPos, math::vec3(1 - u - v, u, v), true);
}
