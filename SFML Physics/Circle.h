#pragma once
#include "stdafx.h"
#include "DrawableBase.h"
class Circle : public Drawable_Base
{
private:
	sf::CircleShape m_circle;
public:
	Circle(Sprite* parent);
	float getRadius() const;
	void setRadius(float radius);
	void draw() const override;

	void move(math::vec2 pos) override;
	void scale(math::vec2 s) override;
	void rotate(float angle) override;

	void move(float x, float y) override;
	void scale(float x, float y) override;

	void setPos(math::vec2 position) override;
	void setScale(math::vec2 scale) override;
	void setRotation(float angle) override;

	void setPos(float x, float y) override;
	void setScale(float x, float y) override;

	void setColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a=255);

	math::vec2 getPos()const override;
	math::vec2 getScale()const override;
	float getRotation()const override;

	void advance(float dt = 0.1) override;
};