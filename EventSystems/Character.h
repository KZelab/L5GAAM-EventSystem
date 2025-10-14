#pragma once

#include <string>
#include <iostream>
#include "Vector3.h"

class Character
{
private:
	
	std::string name;
	int health, strength, id;

	Vector3* position;

public:
	Character(std::string name, int health, int strength, int id, Vector3* pos)
	{
		this->name = name;
		this->health = health;
		this->strength = strength;
		this->id = id;
		this->position = pos;
		
	}

	~Character() {};


	void setHealth(int h)
	{
		this->health = h;
	}

	void setStrength(int s)
	{
		this->strength = s;
	}
	void setPosition(Vector3* v)
	{
		this->position = v;
	}


	std::string getName()
	{
		return this->name;
	}
	int getHealth()
	{
		return this->health;
	}
	int getStrength()
	{
		return this->strength;
	}
	Vector3* getPosition()
	{
		return this->position;
	}
	int getId()
	{
		return this->id;
	}

	//virtual methods
	virtual void info() = 0;
	void takeDamage(int damage)
	{
		this->health = this->health - damage;
	}


	//if dead return false 
	bool healthCheck()
	{
		if (this->health <= 0)
		{
			return true;
		}
		return false;
	}
};