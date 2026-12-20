// ALSimulation.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <iostream>
#include "SFML/Window/Event.hpp"
#include "Program.h"

void handleEvents(Program& program)
{
	sf::Event e;
	while (program.window().pollEvent(e))
	{
		switch (e.type)
		{
		case sf::Event::EventType::Closed:
		{
			program.stop();
		}
			break;
		case sf::Event::EventType::KeyPressed:
		{
			if (e.key.code == sf::Keyboard::Escape)
			{
				program.stop();
			}
		}
			break;
		case sf::Event::EventType::KeyReleased:
			break;
		case sf::Event::EventType::MouseButtonPressed:
		{
			auto uScreenPosition = sf::Mouse::getPosition(program.window());
			auto screenPosition = static_cast<sf::Vector2f>(uScreenPosition);
			auto worldPosition = program.window().mapPixelToCoords(uScreenPosition);
			program.clickEvent(e.mouseButton.button, screenPosition, worldPosition);
		}
			break;
		case sf::Event::EventType::MouseButtonReleased:
			break;
		case sf::Event::EventType::MouseMoved:
			break;
		case sf::Event::EventType::MouseWheelScrolled:
		{
			program.mouseScrollEvent(e.mouseWheelScroll.delta);
		}
			break;
		case sf::Event::EventType::Resized:
		{
			auto windowSize = program.window().getSize();
			program.resize(windowSize);
		}
			break;
		}
	}
}



int main()
{
	Program program;

	sf::Clock deltaClock;
	float deltaTime = 1.0f / 60.0f;

	while (program.isRunning())
	{
		program.updateDeltaTime(deltaTime);

		handleEvents(program);

		program.frame();

		deltaTime = (deltaTime + deltaClock.getElapsedTime().asSeconds()) / 2.0f;
		deltaClock.restart();
	}

    return 0;
}

