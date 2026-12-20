#include "stdafx.h"
#include "SpriteInstance.h"
#include "physics.h"
#include "DrawableBase.h"
#include "state.h"

SpriteInstance::SpriteInstance(Sprite* parent) { m_type = DT_CIRCLE; m_parent = parent; }
	
	SpriteInstance::SpriteInstance(const SpriteInstance& spri) {}

	SpriteInstance::~SpriteInstance(){}

	void SpriteInstance::setPos(math::vec2 position)
	{
		setPos(position.x, position.y);
	}

	void SpriteInstance::setScale(math::vec2 scale)
	{
		setScale(scale.x, scale.y);
	}

	void SpriteInstance::setRotation(float angle)
	{
		m_sprite.setRotation(angle);
	}

	void SpriteInstance::setPos(float x, float y)
	{
		m_sprite.setPosition(x, y);
	}
	void SpriteInstance::setScale(float x, float y)
	{
		m_sprite.setScale(x, y);
	}

	math::vec2 SpriteInstance::getPos()const{ return math::vec2(m_sprite.getPosition().x, m_sprite.getPosition().y); }
	math::vec2 SpriteInstance::getScale()const{ return math::vec2(m_sprite.getScale().x, m_sprite.getScale().y); }
	float SpriteInstance::getRotation()const{ return m_sprite.getRotation(); }

	void SpriteInstance::draw() const
	{
		stateptr->window().draw(m_sprite);
	}

	void SpriteInstance::move(math::vec2 pos)
	{
		move(pos.x, pos.y);
	}
	void SpriteInstance::scale(math::vec2 s)
	{
		scale(s.x, s.y);
	}
	void SpriteInstance::rotate(float angle)
	{
		m_sprite.rotate(angle);
	}

	void SpriteInstance::move(float x, float y)
	{
		m_sprite.move(x, y);
	}
	void SpriteInstance::scale(float x, float y)
	{
		m_sprite.scale(x, y);
	}

	void SpriteInstance::advance(float dt)
	{
		math::vec2 currentPos = getPos();
		currentPos += m_velocity*dt;
		setPos(currentPos);
	}
