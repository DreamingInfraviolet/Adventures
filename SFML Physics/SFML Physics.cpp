#include "stdafx.h"
#include "State.h"
#include "World.h"
#include "Sprite.h"
#include "Circle.h"
#include <chrono>




float clamp(float n, float min, float max)
{
	return (n<min) ? min : ((n>max) ? max : n);
}

int main()
{
	// Create the main window
	State state(800, 600);

	Sprite* sprite = state.world().createSprite();

	Circle* c1 = reinterpret_cast<Circle*>(sprite->createInstance(DT_CIRCLE));
	Circle* c2 = reinterpret_cast<Circle*>(sprite->createInstance(DT_CIRCLE));

	c1->setRadius(50);
	c2->setRadius(90);
	c1->setColour(230, 240, 100);

	c1->setPos(200, 200);
	c2->setPos(400, 200);

	c1->setVelocity(math::vec2(0.04, 0));
	c2->setVelocity(math::vec2(-0.04, 0));

	while (stateptr->window().isOpen())
	{
		state.timer().beginFrame();
		sf::Event evt;
		stateptr->window().clear();

		while (stateptr->window().pollEvent(evt))
		{
			switch (evt.type)
			{
				case sf::Event::MouseMoved:
				{
					break;
				}
			}
		}


		c1->advance(state.timer().deltaTime());
		c2->advance(state.timer().deltaTime());

		state.world().advancePhysics();
		state.world().draw();
		state.dd().draw();
		stateptr->window().display();

		state.timer().endFrame();
	}


	std::cin.get();
}