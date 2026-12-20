#pragma once
#include "stdafx.h"
#include "DebugDraw.h"
#include "World.h"
#include "timer.h"
class DebugDraw;

class State;
extern State* stateptr;
class State
{
private:
	unsigned m_width, m_height;
	sf::RenderWindow m_window;
	DebugDraw m_dd;
	World* m_world;
	Timer m_timer;
public:
	State(unsigned width, unsigned height);
	~State();
	unsigned width();
	unsigned height();
	sf::RenderWindow& window();
	DebugDraw& dd() { return m_dd; }
	World& world () { return *m_world; }
	Timer& timer() { return m_timer; }
};
