#pragma once

#include "Vector3.h"
#include <vector>

class Event
{
public:
	virtual ~Event() = default;
};


class EnemyDefeatEvent : public Event
{
public: 
	int EnemyID;

	Vector3 position;

	EnemyDefeatEvent(int id, const Vector3& pos) : EnemyID(id), position(pos) {};
};

class NewAreaExploredEvent : public Event
{
public:
	std::vector<Vector3*> boundaryCoords;

	NewAreaExploredEvent(std::vector<Vector3*> coords) : boundaryCoords(coords) {};

};