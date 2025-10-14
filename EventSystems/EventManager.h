#pragma once
#include "Event.h"
#include <vector>


class EventListener
{
public: 
	virtual void OnEvent(Event* event) = 0;
};

class EventManager
{
public:
	void AddListener(EventListener* listener)
	{
		listeners.push_back(listener);
	}
	void RemoveListener(EventListener* listener)
	{
		listeners.erase(std::remove(listeners.begin(), listeners.end(), listener), listeners.end());
	}
	void DispatchEvent(Event* event)
	{
		for (auto listener : listeners)
		{
			listener->OnEvent(event);
		}
	}

private:
	std::vector<EventListener*> listeners;
};