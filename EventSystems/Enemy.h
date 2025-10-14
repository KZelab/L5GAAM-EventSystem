#pragma once

#include "Character.h"

class Enemy :public Character
{
public:
	Enemy(std::string name, int health, int strength, int id, Vector3* position) : Character(name, health, strength, id, position) {}

	void info() override
	{
		std::cout << "My name is: " << this->getName() << " and I am a enemy! MY health is currently: " << this->getHealth() << " and my strength is << " << this->getStrength() << std::endl;
	}
};

