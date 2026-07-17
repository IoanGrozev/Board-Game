#include "Base.h"
#include <iostream>

unsigned int START_CAPACITY_OF_GENERALS = 7;

Base::Base(unsigned int money, unsigned int capacityOfNormalUnits):container(capacityOfNormalUnits+ START_CAPACITY_OF_GENERALS),factory()
{
	this->arena = nullptr;
	this->money = money;
	this->capacityOfAllUnits = capacityOfNormalUnits+ START_CAPACITY_OF_GENERALS;
	this->capacityOfNormalUnits = capacityOfNormalUnits;
	countOfNormalUnits = 0;
	
}



void Base::addUnits(Unit* unit)
{
	container.addUnit(unit);
	if (countOfNormalUnits >= capacityOfAllUnits)
	{
		capacityOfAllUnits *= 2;
	}
	++countOfNormalUnits;
}

void Base::loadCommander(const std::string& name, const std::string& type)
{
}



void Base::loadUnitsInFile(std::ofstream& file) const
{
	container.loadUnitsInFile(file);
}

void Base::removeDeadUnit()
{
	container.removeDeadUnit();
}

void Base::setArena(Arena* arena)
{
	if (arena == nullptr)
	{
		throw std::invalid_argument("");
	}
	this->arena = arena;
}

void Base::printAllUnits() const
{
	for (size_t i = 0; i < capacityOfAllUnits; i++)
	{
		if (getUniteByIndex(i)!=nullptr)
		{
			getUniteByIndex(i)->print();
			std::cout << std::endl;
		}
	}
}

void Base::removeCommanderFromFactory()
{
	factory.removeComanderFactories();
}

void Base::destroyAllDeadUnits()
{
	container.destroyAllDeadUnits();
}

unsigned int Base::getCountOfNormalUnits() const
{
	return countOfNormalUnits;
}

unsigned int Base::getCapacityOfNormalUnits() const
{
	return capacityOfNormalUnits;
}

void Base::getBonus()
{
	money += 1000;
}

const Unit* Base::getUniteByIndex(unsigned int index) const
{
	return container.getUnitByIndex(index);
}

Unit* Base::getUniteByIndex(unsigned int index)
{
	return container.getUnitByIndex(index);
}

Unit* Base::getUniteByNumber(unsigned int number)
{
	return container.getUnitByNumber(number);
}

Unit* Base::getBoss(const char* name)
{
	return container.getBoss(name);
}

unsigned int Base::getCountOfUnits() const
{
	return countOfNormalUnits;
}

unsigned int Base::getCapacityOfAllUnits() const
{
	return capacityOfAllUnits;
}

unsigned int Base::getCapacityOfUnits() const
{
	return capacityOfNormalUnits;
}

unsigned int Base::getGold() const
{
	return money;
}

bool Base::checkIsUnitThere(const Unit* unit)
{
	return container.checkIsUnitThere(unit);
}

bool Base::isNameUnique(const std::string& name)
{
	return container.isThatNameIsUnique(name);
}

