#include "AliveUnits.h"
#include <iostream>


unsigned int AliveUnits::countOfAliveUnits = 0;

AliveUnits::AliveUnits(unsigned int health, unsigned int damage, unsigned int value, ArmorType arm, unsigned int strikesHealth) :
	Unit(health, damage,  value,  arm,  strikesHealth)
{
	++countOfAliveUnits;
}

AliveUnits::AliveUnits(const AliveUnits& other):Unit(other)
{
	++countOfAliveUnits;
}

AliveUnits::~AliveUnits()
{
	--countOfAliveUnits;
}

unsigned int AliveUnits::getCountOfAliveUnits()
{
	return countOfAliveUnits;
}

void AliveUnits::print() const
{
	Unit::print();
	std::cout << tellTeam();
	if (areYouCommander() == 1)
	{
		std::cout << "Commannder\n";
	}
}

const char* AliveUnits::tellTeam() const
{
	return "Alive";
}

bool AliveUnits::areYouCommander() const
{
	return false;
}

unsigned int AliveUnits::getCountOfUnitsOfThatType() const
{
	return getCountOfAliveUnits();
}
