#pragma once
#include "stdafx.h"
#include "Sprite.h"
#include "physics.h"
#include "state.h"
#include "DrawableBase.h"

class SpriteInstance : public Drawable_Base
{
private:
	friend class Sprite;
	sf::Sprite m_sprite;
	//PhysicsObject m_obj;
	Sprite* m_parent;

	SpriteInstance(Sprite* parent);
	SpriteInstance(const SpriteInstance& spri);
public:
	~SpriteInstance();

	void setPos(math::vec2 position) override;
	void setScale(math::vec2 scale) override;
	void setRotation(float angle) override;

	void setPos(float x, float y) override;
	void setScale(float x, float y) override;

	math::vec2 getPos() const override;
	math::vec2 getScale()const  override;
	float getRotation()const override;

	void draw() const override;

	void move(math::vec2 pos) override;
	void scale(math::vec2 s) override;
	void rotate(float angle) override;

	void move(float x, float y) override;
	void scale(float x, float y) override;

	void advance(float dt = 0.1) override;
};