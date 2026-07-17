#include "BaseOfUndead.h"
#include "Arena.h"
#include "Debuc.h"
#include "DeadKnight.h"
#include "Ghool.h"
#include "Ghost.h"
#include "Lich.h"
#include "Necromancer.h"
#include "Revenant.h"
#include "Skelet.h"
#include "WordOfTerror.h"
#include "Zombie.h"

BaseOfUndead::BaseOfUndead(unsigned int money, unsigned int capacity):Base(money,capacity)
{
	DebucCreator* debucCreator = new(std::nothrow) DebucCreator;
	DeadKnightCreator* deadKnightCreator = new(std::nothrow) DeadKnightCreator;
	GhoolCreator* ghoolCreator = new(std::nothrow) GhoolCreator;
	GhostCreator* ghostCreator = new(std::nothrow) GhostCreator;
	LichCreator* magicianCreator = new(std::nothrow) LichCreator;
	NecromancerCreator* necromancerCreator = new(std::nothrow) NecromancerCreator;
	RevenantCreator* revenantCreator = new(std::nothrow) RevenantCreator;
	SkeletCreator* skeletCreator = new(std::nothrow) SkeletCreator;
	WordOfTerrorCreator* wordOfTerrorCreator = new(std::nothrow) WordOfTerrorCreator;
	ZombieCreator* zombieCreator = new(std::nothrow) ZombieCreator;
	if (debucCreator == nullptr || deadKnightCreator == nullptr || ghoolCreator == nullptr
		|| ghostCreator == nullptr || magicianCreator == nullptr || necromancerCreator == nullptr || revenantCreator == nullptr
		|| skeletCreator == nullptr || skeletCreator == nullptr || wordOfTerrorCreator == nullptr)
	{
		delete debucCreator;
		delete deadKnightCreator;
		delete ghoolCreator;
		delete ghostCreator;
		delete magicianCreator;
		delete necromancerCreator;
		delete revenantCreator;
		delete skeletCreator;
		delete wordOfTerrorCreator;
		delete zombieCreator;
		throw "Error";
	}
	factory.registerUnit(debucCreator);
	factory.registerUnit(deadKnightCreator);
	factory.registerUnit(ghoolCreator);
	factory.registerUnit(ghostCreator);
	factory.registerUnit(magicianCreator);
	factory.registerUnit(necromancerCreator);
	factory.registerUnit(revenantCreator);
	factory.registerUnit(skeletCreator);
	factory.registerUnit(wordOfTerrorCreator);
	factory.registerUnit(zombieCreator);
}

void BaseOfUndead::buyUnit(const std::string& typeOfUnit)
{
	if (getCountOfNormalUnits() - CommanderOfUndead::getCountOfCommandersOfType() == getCapacityOfNormalUnits())
	{
		std::cout << "The base is full. \n";
		return;
	}
	try
	{
		Unit* u = factory.createUnit(typeOfUnit, money);
		if (u == nullptr)
		{
			std::cout << "Buying of unit was unsuccsessful. \n ";
			return;
		}
		addUnits(u);
	}
	catch (...)
	{
		std::cout << "Buying of unit was unsuccsessful. \n ";
	}

}

void BaseOfUndead::loadCommander(const std::string& name, const std::string& type)
{
	try
	{
		Unit* u = factory.createCommander(type, name);
		if (u == nullptr)
		{
			std::cout << "Buying of unit was unsuccsessful. \n ";
			return;
		}
		addUnits(u);
	}
	catch (...)
	{
		std::cout << "Buying of unit was unsuccsessful. \n ";
	}
}

void BaseOfUndead::addUnits(Unit* unit)
{
	if (unit == nullptr || unit->tellTeam() != "Undead")
	{
		return;
	}
	Base::addUnits(unit);
}

void BaseOfUndead::sendUnitToArena(unsigned int index)
{
	arena->addUnitToAliveArmy(getUniteByIndex(index));
}

void BaseOfUndead::sendUnitToArena(Unit* unit)
{
	if(checkIsUnitThere(unit)==1)
	arena->addUnitToUndeadUnit(unit);
}

void BaseOfUndead::sendUnitsToArena()
{
	unsigned int capacity = getCapacityOfNormalUnits();
	for (size_t i = 0; i < capacity; i++)
	{
		if (getUniteByIndex(i) != nullptr)
		{
			if (rand() % 2 == 0)
			{
				continue;
			}
			sendUnitToArena(getUniteByIndex(i));
		}
	}
}

unsigned int BaseOfUndead::baseProcessing()
{
	destroyAllDeadUnits();
	buyUnits();
	sendUnitsToArena();
	return 1;
}

void BaseOfUndead::buyUnits()
{
	while (true)
	{
		if (getCountOfNormalUnits() - CommanderOfUndead::getCountOfCommandersOfType() == getCapacityOfNormalUnits())
		{
			return;
		}
		if ((rand() % 2) == 0)
		{
			return;
		}
		addUnits(factory.createUnit(rand() % factory.getCount(), money));
	}
}
