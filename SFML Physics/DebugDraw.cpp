#include "stdafx.h"
#include "DebugDraw.h"
#include "state.h"



	void DebugDraw::addCrosshair(math::vec2 cross)
	{
		addCrosshair(int(cross.x), int(cross.y));
	}
	void DebugDraw::addCrosshair(int x, int y)
	{
		crosshairs.push_back(std::make_pair(x, y));
	}
	void DebugDraw::draw()
	{
		static float size = 10;
		static sf::Color color;

		for (int i = crosshairs.size() - 1; i > -1; --i)
		{
			color.r = ((i + 5) * 10) % 255; color.g = ((i + 5) * 20) % 255; color.b = (i % 100);
			sf::Vertex lineX[] =
			{
				sf::Vertex(sf::Vector2f(crosshairs[i].first - 10, crosshairs[i].second), color),
				sf::Vertex(sf::Vector2f(crosshairs[i].first + 10, crosshairs[i].second), color)
			};
			sf::Vertex lineY[] =
			{
				sf::Vertex(sf::Vector2f(crosshairs[i].first, crosshairs[i].second - 10), color),
				sf::Vertex(sf::Vector2f(crosshairs[i].first, crosshairs[i].second + 10), color)
			};

			stateptr->window().draw(lineX, 2, sf::Lines);
			stateptr->window().draw(lineY, 2, sf::Lines);
		}
		crosshairs.clear();
	}