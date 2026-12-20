#pragma once
#include "SFML\System\Vector2.hpp"
/** Provides a view into an image-like object. This view can be used to extract relevant information from an image.
  * While this object behaves like a greyscale image, it may not be one underneath: it may be procedurally generated, etc.
  * For example, if this is an object representing the presence of water at a location, the value may be
  * computed from a heightmap. */
template <class T>
class IImageDataView
{
public:
	/** Fetch the represented information at a location */
	virtual	T fetchValue(const sf::Vector2f& coordinates) = 0;
};