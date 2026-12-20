#pragma once
#include "SFML\Graphics\Texture.hpp"
#include "SFML\Graphics\RectangleShape.hpp"
#include "quickhash64.h"

class Map : public sf::Image
{
	// Rectangle shape to act as a sprite
	sf::RectangleShape mShape;

	// Use simple hash function to determine whether image needs to be reuploaded to the GPU
	// @TODO: Consider fixing code to remove this requirement
	unsigned long long mHash = 0;

	// Texture in GPU memory
	sf::Texture mTexture;

public:
	Map() : sf::Image()
	{
		mShape.setPosition(sf::Vector2f(0, 0));
	}

	void drawTo(sf::RenderWindow& window)
	{
		auto newHash = hash();
		bool needsReuploading = mHash != newHash;

		if (needsReuploading)
		{
			// If first time, load, otherwise update
			if (mHash == 0)
			{
				mTexture.loadFromImage(*this);
			}
			else
			{
				mTexture.update(*this);
			}

			mHash = newHash;
		}

		mShape.setSize(static_cast<sf::Vector2f>(getSize()));
		mShape.setTexture(&mTexture);
		window.draw(mShape);
	}

	unsigned long long hash()
	{
		return quickhash64(reinterpret_cast<const char*>(getPixelsPtr()), getSize().x * getSize().y * 4);
	}
};