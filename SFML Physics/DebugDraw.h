#pragma once
#include "stdafx.h"
class DebugDraw
{
private:
	std::vector<std::pair<int, int>> crosshairs;
public:
	void addCrosshair(math::vec2 cross);
	void addCrosshair(int x, int y);
	void draw();
};