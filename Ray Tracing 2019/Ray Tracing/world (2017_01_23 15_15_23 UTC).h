#pragma once
class World
{
public:
	Triangle3D testTri;

	World()
	{
	}
	bool initialise()
	{
		testTri = Triangle3D(math::vec3(3, 1, -1), math::vec3(3, -1, -1), math::vec3(3, 0, 1));
		return true;
	}

	void shutdown()
	{
	}
};