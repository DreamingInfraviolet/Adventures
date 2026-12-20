#pragma once
#include <cassert>
#include <math.h>
#include "SFML\System\Vector2.hpp"
#include "Map.h"
#include "IImageDataView.h"
#include "Util.h"

class HeightmapImageView : public IImageDataView<float>
{
	const Map* mSource;
public:
	HeightmapImageView(const Map& source)
		: mSource(&source)
	{

	}

	float fetchValue(const sf::Vector2f& coordinates) override
	{
		assert(mSource);

		sf::Color colour = mSource->getPixel(floor(coordinates.x), floor(coordinates.y));

		return colour.r / 255.0f;
	}
};