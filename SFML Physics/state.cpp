#include "stdafx.h"
#include "State.h"
State* stateptr;

	State::State(unsigned width, unsigned height) : m_window(sf::VideoMode(width, height), "SFML Physics"), m_width(width), m_height(height)
	{
		stateptr = this;
		sf::Sprite spr;
		m_world = new World;
		//m_window.setVerticalSyncEnabled(true);
	}
	State::~State()
	{
		if (m_world) delete m_world;
	}
	unsigned State::width(){ return m_width; }
	unsigned State::height(){ return m_height; }
	sf::RenderWindow& State::window(){ return m_window; }