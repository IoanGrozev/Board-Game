#include "UndeadUnits.h"
#include <iostream>

unsigned int UndeadUnits::countOfUndeadUnits = 0;

UndeadUnits::UndeadUnits(unsigned int health, unsigned int damage, unsigned int value, ArmorType arm, unsigned int strikesHealth):
	Unit(health, damage, value, arm, strikesHealth)
{
	
	++countOfUndeadUnits;
}

UndeadUnits::UndeadUnits(const UndeadUnits& other):Unit(other)
{
	++countOfUndeadUnits;
}

UndeadUnits::~UndeadUnits()
{
	--countOfUndeadUnits;
}

unsigned int UndeadUnits::getCountOfUndeadUnits()
{
	return countOfUndeadUnits;
}

void UndeadUnits::print() const
{
	Unit::print();
	if (areYouCommander() == 1)
	{
		std::cout << "Commander\n";
	}
}

const char* UndeadUnits::tellTeam() const
{
	return "Undead";
}

bool UndeadUnits::areYouCommander() const
{
	return false;
}

unsigned int UndeadUnits::getCountOfUnitsOfThatType() const
{
	return getCountOfUndeadUnits();;
}
