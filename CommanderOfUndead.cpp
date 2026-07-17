#include "CommanderOfUndead.h"
#include <iostream>

unsigned int CommanderOfUndead::countOfCommanders = 0;

CommanderOfUndead::CommanderOfUndead(const std::string& name, unsigned int health, unsigned int damage, unsigned int value, ArmorType arm,
	unsigned int strikesHealth):UndeadUnits(health,damage,value,arm,strikesHealth)
{	
	this->name = name;
	++countOfCommanders;
}

CommanderOfUndead::CommanderOfUndead(const CommanderOfUndead& other):UndeadUnits(other)
{
	++countOfCommanders;
}

CommanderOfUndead& CommanderOfUndead::operator=(const CommanderOfUndead& other)
{
	if (this != &other)
	{
		this->name = other.name;
		UndeadUnits::operator=(other);
	}
	return *this;
}

CommanderOfUndead::~CommanderOfUndead()
{
	--countOfCommanders;
}

unsigned int CommanderOfUndead::getCountOfCommandersOfType()
{
	return countOfCommanders;
}

void CommanderOfUndead::print() const
{
	std::cout << "Name: " << name << std::endl;
	UndeadUnits::print();
}

bool CommanderOfUndead::areYouCommander() const
{
	return true;
}

const std::string& CommanderOfUndead::getName() const
{
	return name;
}
