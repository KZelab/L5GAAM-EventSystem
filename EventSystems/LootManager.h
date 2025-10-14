#pragma once

#include <iostream>

#include "EventManager.h"
#include <vector>
#include <cstdlib>
#include <ctime>


struct Reward
{
	int itemId, quantity, itemLevel, durability, rarity;
	std::string name;

	Reward(int id, int qty, std::string n, int lvl, int dura, int rarity) :
		itemId(id), quantity(qty), name(n), itemLevel(lvl), durability(dura), rarity(rarity) {}
};

class LootManager : public EventListener
{
public:

	LootManager()
	{
		this->populateLootTable();
	}
	void OnEvent(Event* event) override
	{
		if (EnemyDefeatEvent* ede = dynamic_cast<EnemyDefeatEvent*>(event))
		{
			std::cout << "The enemy was defeated and loot was awarded " << std::endl;
			std::cout << "Loot received!! " << this->rollForLoot().name << std::endl;
			std::cout << "X: " << ede->position.x << " Y: " << ede->position.y << " Z: " << ede->position.z << std::endl;
			std::cout << "Enemy ID: " << ede->EnemyID << std::endl;
		}

		if (NewAreaExploredEvent* newAreaExplored = dynamic_cast<NewAreaExploredEvent*>(event))
		{
			std::cout << "You have entered the forbbiden forrest and now you get a sword to defend yourself" << std::endl;
		}
	}

private:
	std::vector<Reward> lootTable;

	void populateLootTable()
	{
		Reward r1(1, 10, "Farts", 100, 5, 5);
		lootTable.push_back(r1);
		Reward r2(2, 10, "Wet Farts", 100, 5, 5);
		lootTable.push_back(r2);
		Reward r3(3, 10, "Jurassic Farts", 100, 5, 5);
		lootTable.push_back(r3);
		Reward r4(4, 10, "Lumpy Farts", 100, 5, 5);
		lootTable.push_back(r4);
		Reward r5(5, 10, "Oh no they're coming fast Farts", 100, 5, 5);
		lootTable.push_back(r5);
	}


	Reward rollForLoot()
	{
		std::srand(std::time(0));
		std::cout << "Toot for loot" << std::endl;
		return lootTable[std::rand() % lootTable.size()];
	}
};

