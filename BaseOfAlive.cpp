#include "BaseOfAlive.h"
#include "Arena.h"
#include "BladesDancer.h"
#include "HunterOfUndead.h"
#include "FootSoldier.h"
#include "Knight.h"
#include "Magician.h"
#include "Medic.h"
#include "Paladin.h"
#include "Shooter.h"



BaseOfAlive::BaseOfAlive(unsigned int money, unsigned int capacity):Base(money,capacity)
{
	BladeDancerCreator* bladeDancerCreator = new(std::nothrow) BladeDancerCreator;
	HunterOfUndeadCreator* hunterOfUndeadCreator = new(std::nothrow) HunterOfUndeadCreator;
	FootSoldierCreator* footSoldierCreator = new(std::nothrow) FootSoldierCreator;
	KnightCreator* knightCreator = new(std::nothrow) KnightCreator;
	MagicianCreator* magicianCreator = new(std::nothrow) MagicianCreator;
	MedicCreator* medicCreator = new(std::nothrow) MedicCreator;
	PaladinCreator* paladinCreator = new(std::nothrow) PaladinCreator;
	ShooterCreator* shooterCreator = new(std::nothrow) ShooterCreator;
	if (bladeDancerCreator == nullptr || hunterOfUndeadCreator == nullptr || footSoldierCreator == nullptr
		|| knightCreator == nullptr || magicianCreator == nullptr || medicCreator == nullptr || paladinCreator == nullptr
		|| shooterCreator == nullptr)
	{
		delete bladeDancerCreator;
		delete hunterOfUndeadCreator;
		delete footSoldierCreator;
		delete knightCreator;
		delete magicianCreator;
		delete medicCreator;
		delete paladinCreator;
		delete shooterCreator;
		throw "Error";
	}
	factory.registerUnit(bladeDancerCreator);
	factory.registerUnit(hunterOfUndeadCreator);
	factory.registerUnit(footSoldierCreator);
	factory.registerUnit(knightCreator);
	factory.registerUnit(magicianCreator);
	factory.registerUnit(medicCreator);
	factory.registerUnit(paladinCreator);
	factory.registerUnit(shooterCreator);

}

void BaseOfAlive::buyUnit(const std::string& typeOfUnit)
{
	if (getCountOfNormalUnits() - CommanderOfAlive::getCountOfCommanderType() == getCapacityOfNormalUnits())
	{
		std::cout<<"The base is full. \n";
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

void BaseOfAlive::addUnits(Unit* unit)
{
	if (unit == nullptr || unit->tellTeam() != "Alive")
	{
		return;
	}
	Base::addUnits(unit);
}

unsigned int BaseOfAlive::baseProcessing()
{
	destroyAllDeadUnits();
	char buff[64];
	while (true)
	{
		std::cout << "Enter command: Start, Buy,Send,Print,Exit  \n";
		std::cin >> buff;
		if (strcmp(buff, "Start") == 0)
		{
			return 1;
		}
		else if (strcmp(buff, "Buy") == 0)
		{
			buyUnits();
		}
		else if (strcmp(buff, "Send") == 0)
		{
			sendUnitsToArena();
		}
		else if (strcmp(buff, "Print") == 0)
		{
			printAllUnits();
		}
		else if (strcmp(buff, "Exit") == 0)
		{
			return 0;
		}
		else
		{
			std::cout << "Invalid command. \n";
		}
	}
	return 1;
}

void BaseOfAlive::buyUnits()
{
	char buff[64];
	while (true)
	{
		std::cout << "Enter command: Create,Balance,Exit \n";
		std::cin >> buff;
		if (strcmp(buff, "Exit") == 0)
		{
			return;
		}
		else if (strcmp(buff, "Create") == 0)
		{
			if (getCountOfUnits() >= getCapacityOfUnits())
			{
				std::cout << "The base is full. \n";
				continue;
			}
			std::cout << "Enter type of unite: ";
			std::cin >> buff;
			buyUnit(buff);
		}
		else if(strcmp(buff, "Balance") == 0)
		{
			std::cout << money <<std::endl;
		}
		else
		{
			std::cout << "Invalid command. \n";
		}

	}
}

void BaseOfAlive::sendUnitsToArena()
{
	char buff[64];
	unsigned int number;
	while (true)
	{
		std::cout << "Enter command:Select-Boss<name>,Select<item><times> ,Print-Units,Exit: ";
		std::cin >> buff;
		if (strcmp(buff, "Select-Boss") == 0)
		{
			std::cin >> buff;
			sendUnitToArena(getBoss(buff));
		}
		else if (strcmp(buff, "Select") == 0)
		{
			unsigned int times = 0;
			std::cout << "Enter type of unit. \n";
			std::cin >> buff;
			std::cout << "Enter quantity of unit. \n";
			std::cin >> times;
			unsigned int capacity = getCapacityOfNormalUnits();

			for (size_t i = 0; i < capacity; i++)
			{
				if (times == 0)
				{
					break;
				}
				Unit* unit = getUniteByIndex(i);
				if (unit != nullptr && strcmp(buff, unit->tellType()) == 0)
				{
					--times;
					sendUnitToArena(unit);
				}
			}
		}
		else if (strcmp(buff, "Print-Units") == 0)
		{
			printAllUnits();
		}
		else if (strcmp(buff, "Exit") == 0)
		{
			return;
		}
		else
		{
			std::cout << "Invalid command. \n";
		}
	}
}

void BaseOfAlive::loadCommander(const std::string& name, const std::string& type)
{
	try
	{
		Unit* u = factory.createCommander(type, name);
		if (u == nullptr)
		{
			std::cout << "Unsuccsessful add of unit. \n ";
			return;
		}
		addUnits(u);
	}
	catch (...)
	{
		std::cout << "Buying of unit was unsuccsessful. \n ";
	}

}

void BaseOfAlive::sendUnitToArena(unsigned int index)
{
	arena->addUnitToAliveArmy(getUniteByIndex(index));
}

void BaseOfAlive::sendUnitToArena(Unit* unit)
{	
	if (unit == nullptr)
	{
		std::cout << "There is invalid unit. \n";
	}
	if (checkIsUnitThere(unit) == 1)
	arena->addUnitToAliveArmy(unit);
}
