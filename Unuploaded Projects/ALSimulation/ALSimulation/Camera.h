#pragma once
#include "SFML\Graphics\RenderWindow.hpp"
#include <cassert>

class Camera
{
private:
	sf::View mView;
	sf::Window* mWindow = nullptr;
	float mPanSpeedMultiplier = 800.0f;
	float mZoomEpsilonMultiplier = 2.0f;
	float mSpeedBoostMultipier = 2.0f;

	float getZoomLevel() const
	{
		assert(mWindow);
		return mView.getSize().x / mWindow->getSize().y;
	}

public:
	Camera(const sf::Vector2f& centre = sf::Vector2f())
		: mView(sf::FloatRect(0, 0, 1000, 1000))
	{
		mView.setCenter(centre);
	}

	void pan(const sf::Vector2f& direction)
	{
		mView.move(sf::Vector2f(direction.x, -direction.y) * getZoomLevel() * mPanSpeedMultiplier);
	}

	void zoom(sf::Vector2f centreOfZoom, const float velocity)
	{
		// Zoom towards mouse:
		// xz + c = x
		// xz - x = -c
		// x(1 - z) = c
		
		const float amount = std::max(0.f, 1 - velocity * mZoomEpsilonMultiplier);

		// Zoom by factor
		mView.zoom(amount);
		
		auto viewSize = mView.getSize();

		// Set origin to centre of window
		assert(mWindow);
		centreOfZoom -= sf::Vector2f(mWindow->getSize().x / 2, mWindow->getSize().y / 2);

		// Compute unscaled amount by which we should move the camera
		auto moveAmount = centreOfZoom * (1 - amount);

		// Scale from window coordinates to world coordinates
		moveAmount *= mView.getSize().x / mWindow->getSize().x;

		mView.move(moveAmount);

	}

	void setAspect(const float aspectRatio)
	{
		auto centre = mView.getCenter();
		auto size = mView.getSize();
		size.y = size.x / aspectRatio;
		mView.reset(sf::FloatRect(centre.x - size.x / 2.0f, centre.y - size.y / 2.0f, size.x, size.y));
	}

	sf::Vector2f viewCorner() const
	{
		return mView.getCenter() - mView.getSize() / 2.0f;
	}

	void useIn(sf::RenderWindow& window)
	{
		window.setView(mView);
		mWindow = &window;
	}

	float speedBoostMultiplier() const
	{
		return mSpeedBoostMultipier;
	}
};