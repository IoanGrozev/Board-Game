#include "CommanderOfAlive.h"
#include <iostream>

unsigned int CommanderOfAlive::countOfCommanderType = 0;

CommanderOfAlive::CommanderOfAlive(const std::string& name, unsigned int health, unsigned int damage, 
	unsigned int value, ArmorType arm, unsigned int strikesHealth):AliveUnits(health, damage, value, arm, strikesHealth)
{
	this->name = name;
	++countOfCommanderType;
}

CommanderOfAlive::CommanderOfAlive(const CommanderOfAlive& other):AliveUnits(other)
{
	++countOfCommanderType;
}

CommanderOfAlive& CommanderOfAlive::operator=(const CommanderOfAlive& other)
{	
	if (this != &other)
	{
		this->name = other.name;
		AliveUnits::operator=(other);
	}
	return *this;
}

CommanderOfAlive::~CommanderOfAlive()
{
	--countOfCommanderType;
}

unsigned int CommanderOfAlive::getCountOfCommanderType()
{
	return countOfCommanderType;
}

void CommanderOfAlive::print() const
{
	std::cout << "Name:" << name << std::endl;
	AliveUnits::print();

}

bool CommanderOfAlive::areYouCommander() const
{
	return true;
}

const std::string& CommanderOfAlive::getName() const
{
	return name;
}
