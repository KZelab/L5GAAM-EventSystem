#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <random>
#include "EventManager.h"
#include "LootManager.h"
#include "ExperienceManager.h"
#include "Vector3.h"
#include "Hero.h"
#include "Enemy.h"

std::vector<Enemy> LegionGenerator(int count, std::mt19937& rng)
{
    std::vector<Enemy> enemies;
    enemies.reserve(count);

    std::uniform_int_distribution<int> distX(0, 100);
    std::uniform_int_distribution<int> distY(0, 49);
    std::uniform_int_distribution<int> distZ(0, 99);
    std::uniform_int_distribution<int> distHealth(1, 20);
    std::uniform_int_distribution<int> distStrength(1, 10);

    for (int i = 0; i < count; i++)
    {
        float x = static_cast<float>(distX(rng));
        float y = static_cast<float>(distY(rng));
        float z = static_cast<float>(distZ(rng));
        Vector3* pos = new Vector3(x, y, z);

        std::string name = "bad guy " + std::to_string(i);
        enemies.push_back(Enemy(name, distHealth(rng), distStrength(rng), i, pos));
    }

    return enemies;
}

int main()
{
    // Initialise random number generator once
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> coinFlip(0, 1);

    // Use smart pointers to manage memory automatically
    std::unique_ptr<Hero> hero = std::make_unique<Hero>(
        "Dave", 1000, 100, 500, new Vector3(0.0f, 9.0f, 1.0f)
    );

    hero->info();

    std::vector<Enemy> enemies = LegionGenerator(10, rng);

    std::unique_ptr<EventManager> eventManager = std::make_unique<EventManager>();
    std::unique_ptr<LootManager> lootManager = std::make_unique<LootManager>();
    std::unique_ptr<ExperienceManager> xpManager = std::make_unique<ExperienceManager>();

    eventManager->AddListener(lootManager.get());
    eventManager->AddListener(xpManager.get());

    // Continue whilst hero is alive and enemies remain
    while (!hero->healthCheck() && !enemies.empty())
    {
        std::cout << "\n--- New Round: " << enemies.size() << " enemies remaining ---" << std::endl;

        for (size_t i = 0; i < enemies.size(); )
        {
            std::cout << "\nHero vs " << enemies[i].getName() << std::endl;

            // Determine who attacks first
            int who = coinFlip(rng);

            if (who == 1)
            {
                std::cout << "Enemy attacks first!" << std::endl;
                hero->takeDamage(enemies[i].getStrength());

                // If hero survives, counter-attack
                if (!hero->healthCheck())
                {
                    enemies[i].takeDamage(hero->getStrength());
                }
            }
            else
            {
                std::cout << "Hero attacks first!" << std::endl;
                enemies[i].takeDamage(hero->getStrength());

                // If enemy survives, counter-attack
                if (!enemies[i].healthCheck())
                {
                    hero->takeDamage(enemies[i].getStrength());
                }
            }

            // Check if enemy was defeated
            if (enemies[i].healthCheck())
            {
                std::cout << "\nAn enemy has been defeated, everyone liked that! The defeated enemy: " << std::endl;
                enemies[i].info();

                // Dispatch event before removing enemy
                std::unique_ptr<EnemyDefeatEvent> event = std::make_unique<EnemyDefeatEvent>(
                    enemies[i].getId(), *enemies[i].getPosition()
                );
                eventManager->DispatchEvent(event.get());

                // Remove defeated enemy (don't increment i)
                enemies.erase(enemies.begin() + i);
            }
            else
            {
                // Enemy survived, move to next enemy
                ++i;
            }

            // Check if hero was defeated
            if (hero->healthCheck())
            {
                std::cout << "\nOur mighty hero has fallen!" << std::endl;
                break;
            }
        }
    }

    // Display outcome
    if (enemies.empty())
    {
        std::cout << "Dave has survived the onslaught of enemies!" << std::endl;
    }
    else if (hero->healthCheck())
    {
        std::cout << "Dave has been defeated!" << std::endl;
    }

    // Clean up listeners before objects are destroyed
    eventManager->RemoveListener(lootManager.get());
    eventManager->RemoveListener(xpManager.get());

    return 0;
}