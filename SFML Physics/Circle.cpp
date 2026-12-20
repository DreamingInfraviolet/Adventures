#include "stdafx.h"
#include "Circle.h"
#include "State.h"
#include "physics.h"
#include "State.h"

Circle::Circle(Sprite* parent) : m_circle(1, 60)
{
	m_parent = parent;
	m_type = DT_CIRCLE;
}
float Circle::getRadius() const
{
	return m_circle.getRadius();
}

void Circle::setRadius(float radius)
{
	m_circle.setRadius(radius);
	m_updateSnapshot = true;
}

void Circle::draw() const
{
	stateptr->window().draw(m_circle);
}

void Circle::setPos(math::vec2 position)
{
	setPos(position.x, position.y);
}
void Circle::setScale(math::vec2 scale)
{
	setScale(scale.x, scale.y);
}
void Circle::setRotation(float angle)
{
	m_circle.setRotation(angle);
	m_updateSnapshot = true;
}

void Circle::setPos(float x, float y)
{
	m_circle.setPosition(x-m_circle.getRadius(), y-m_circle.getRadius());
	m_updateSnapshot = true;
}
void Circle::setScale(float x, float y)
{
	m_circle.setScale(x, y);
	m_updateSnapshot = true;
}
math::vec2 Circle::getPos()const
{
	return math::vec2(m_circle.getPosition().x+m_circle.getRadius(), m_circle.getPosition().y+m_circle.getRadius());
}
math::vec2 Circle::getScale()const
{
	return math::vec2(m_circle.getScale().x, m_circle.getScale().y);
}
float Circle::getRotation()const
{
	return m_circle.getRotation();
}

void Circle::setColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
	m_circle.setFillColor(sf::Color(r, g, b, a));
}




void Circle::move(math::vec2 pos)
{
	move(pos.x, pos.y);
}
void Circle::scale(math::vec2 s)
{
	scale(s.x, s.y);
}
void Circle::rotate(float angle)
{
	m_circle.rotate(angle);
	m_updateSnapshot = true;
}

void Circle::move(float x, float y)
{
	m_circle.move(x, y);
	m_updateSnapshot = true;
}
void Circle::scale(float x, float y)
{
	m_circle.scale(x, y);
}

void Circle::advance(float dt)
{
	math::vec2 currentPos = getPos();
	currentPos += m_velocity*dt;
	setPos(currentPos);

}