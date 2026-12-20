#pragma once

class Sprite;

enum DrawType { DT_IMAGE, DT_CIRCLE };

class Drawable_Base
{
protected:
	math::vec2 m_velocity;
	bool m_updateSnapshot;
public:
	DrawType m_type;
	Sprite* m_parent;

	virtual void draw() const = 0;

	virtual void setPos(math::vec2 position) = 0;
	virtual void setScale(math::vec2 scale) = 0;
	virtual void setRotation(float angle) = 0;

	virtual void setPos(float x, float y) = 0;
	virtual void setScale(float x, float y) = 0;

	virtual math::vec2 getPos() const = 0;
	virtual math::vec2 getScale() const = 0;
	virtual float getRotation()const = 0;

	virtual void move(math::vec2 pos) = 0;
	virtual void scale(math::vec2 s) = 0;
	virtual void rotate(float angle) = 0;
	
	virtual void move(float x, float y) = 0;
	virtual void scale(float x, float y) = 0;

	virtual void advance(float dt) = 0;

	virtual math::vec2 getVelocity() const 
	{
		return m_velocity;
	};
	void setVelocity(math::vec2 v)
	{
		m_velocity = v;
	}

	bool updateSnapshot() //Assumes that it's updated.
	{ 
		bool out = m_updateSnapshot;
		m_updateSnapshot = false;
		return out;
	}
};