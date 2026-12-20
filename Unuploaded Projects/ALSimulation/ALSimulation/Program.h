#pragma once
#include "SFML\Graphics\RenderWindow.hpp"
#include "Map.h"
#include "HeightmapImageView.h"
#include "Camera.h"

class Program
{
	int width = 800;
	int height = 600;

	sf::RenderWindow mWindow;
	Camera mCamera;
	Map mMap;
	HeightmapImageView mHeightmapImageView;

	float mDeltaTime;

	float mClickedHeight = 0;

public:

	Program()
		: mWindow(sf::VideoMode(width, height), "AL"),
		  mHeightmapImageView(mMap)
	{
		mWindow.setVerticalSyncEnabled(true);
		mCamera.setAspect(static_cast<float>(width) / height);
		mMap.loadFromFile("assets/terrain.jpg");
	}

	void handleKeyState()
	{
		float speedMultiplier = (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) ? mCamera.speedBoostMultiplier() : 1;

		// Handle input from keyboard state
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			mCamera.pan(sf::Vector2f(0, 1) * speedMultiplier * mDeltaTime);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			mCamera.pan(sf::Vector2f(1, 0) * speedMultiplier * mDeltaTime);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			mCamera.pan(sf::Vector2f(-1, 0) * speedMultiplier * mDeltaTime);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			mCamera.pan(sf::Vector2f(0, -1) * speedMultiplier * mDeltaTime);
		}
	}

	void mouseScrollEvent(int delta)
	{
		auto position = static_cast<sf::Vector2f>(sf::Mouse::getPosition(mWindow));
		mCamera.zoom(position, delta * mDeltaTime);
	}

	void frame()
	{
		handleKeyState();
		draw();
	}

	void draw()
	{
		mCamera.useIn(mWindow);
		mWindow.clear();
		
		// Draw map
		mMap.drawTo(mWindow);

		// Draw rectangle representing the colour we clicked, for debugging
		
		{
			// Set view for 2D drawing
			mWindow.setView(mWindow.getDefaultView());

			// Set up 2D shape
			auto shape = sf::RectangleShape(sf::Vector2f(50, 50));
			shape.setPosition(sf::Vector2f(20, 20));
			const char cColour = static_cast<const char>(mClickedHeight * 255);
			shape.setFillColor(sf::Color(cColour, cColour, cColour));

			// Draw for debugging
			mWindow.draw(shape);

			// Set view for 3D drawing
			mCamera.useIn(mWindow);
		}

		mWindow.display();
	}

	void resize(const sf::Vector2u& usize)
	{
		auto size = static_cast<sf::Vector2f>(usize);
		mCamera.setAspect(size.x / size.y);
	}

	void clickEvent(sf::Mouse::Button button, const sf::Vector2f& screenCoordinates, const sf::Vector2f& worldCoordinates)
	{
		if (worldCoordinates.x < 0 || worldCoordinates.y < 0
			|| worldCoordinates.x >= mMap.getSize().x || worldCoordinates.y >= mMap.getSize().y)
		{
			// We clicked outside of the map
			mClickedHeight = 0;
		}
		else
		{
			mClickedHeight = mHeightmapImageView.fetchValue(worldCoordinates);
		}
	}

	bool isRunning()
	{
		return mWindow.isOpen();
	}

	void stop()
	{
		mWindow.close();
	}

	void updateDeltaTime(float deltaTime)
	{
		mDeltaTime = deltaTime;
	}

	sf::RenderWindow& window()
	{
		return mWindow;
	}
};