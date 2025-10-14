#pragma once

#include <iostream>
#include "EventManager.h"
#include <vector>

class ExperienceManager : public EventListener
{
public:
	void OnEvent(Event* event) override
	{
		if (EnemyDefeatEvent* ede = dynamic_cast<EnemyDefeatEvent*>(event))
		{
			std::cout << "Enemy was defeated and experience was awarded" << std::endl;

			float id = ede->EnemyID;
			ede->position;

			//make a call to the databse to see see how much xp enemy with the ID is worth
			//see where the enemy perished to spawn experience pickups at that location 
		} 
	}
};

