#include "Arena.h"
unsigned int START_CAPACITY_OF_GENERALS_ON_ARENA = 7;

Arena* Arena::arena = nullptr;
Arena::Arena(unsigned int capacity, BaseOfAlive* baseOfAlive, BaseOfUndead* baseOfUndead):aliveArmy(capacity+ START_CAPACITY_OF_GENERALS_ON_ARENA), undeadArmy(capacity+ START_CAPACITY_OF_GENERALS_ON_ARENA)
{
	this->baseOfAlive = baseOfAlive;
	this->baseOfUndead = baseOfUndead;
	try
	{
		deadUnitsForThisRound.reserve(capacity+ (START_CAPACITY_OF_GENERALS_ON_ARENA *2));
	}
	catch (...)
	{
		throw "Error";
	}
	for (size_t i = 0; i < deadUnitsForThisRound.capacity(); i++)
	{
		deadUnitsForThisRound.push_back(nullptr);
	}
}

Arena* Arena::getArena(unsigned int capacity, BaseOfAlive* baseOfAlive, BaseOfUndead* baseOfUndead)
{
	if (arena == nullptr)
	{
		arena = new Arena(capacity, baseOfAlive, baseOfUndead);
		return arena;
	}
	else
	{
		return arena;
	}
	
}

Arena* Arena::getArena()
{
	return arena;
}

Arena::~Arena()
{
	arena = nullptr;
}





unsigned int Arena::getCountOfAliveUnits() const
{
	return aliveArmy.getCount();
}

unsigned int Arena::getCountOfUndeadUnits() const
{
	return undeadArmy.getCount();
}

unsigned int Arena::getDeadAliveUnits() const
{
	return deadAliveUnits;
}

unsigned int Arena::getDeadUndeadUnits() const
{
	return deadUndeadUnits;
}

unsigned int Arena::getCountOfAliveHealers() const
{
	return aliveArmy.getCountOfHealers();
}

unsigned int Arena::getCountOfUndeadHealers() const
{
	return undeadArmy.getCountOfHealers();
}

unsigned int Arena::getCountOfAliveRevivers() const
{
	return aliveArmy.getCountOfRevivers();
}

unsigned int Arena::getCountOfUndeadRevivers() const
{
	return undeadArmy.getCountOfRevivers();
}

unsigned int Arena::getCountOfSurvivedAliveUnits() const
{
	
	unsigned int counter = 0;
	unsigned int capacity = aliveArmy.getCapacity();
	const Unit* unit;
	for (size_t i = 0; i < capacity; i++)
	{
		unit = aliveArmy.getUnitByIndex(i);
		if (unit != nullptr && unit->areYouAlive() == 1)
		{
			++counter;
		}
	}
	return counter;
}

unsigned int Arena::getCountOfSurvivedUndeadUnits() const
{
	unsigned int counter = 0;
	unsigned int capacity = undeadArmy.getCapacity();
	const Unit* unit;
	for (size_t i = 0; i < capacity; i++)
	{
		unit = undeadArmy.getUnitByIndex(i);
		if (unit != nullptr && unit->areYouAlive() == 1)
		{
			++counter;
		}
	}
	return counter;
}



bool Arena::checkIfUnitIsDeadInThatRound(const Unit* unit) const
{
	unsigned int countOfDeadUnits = deadUnitsForThisRound.size();
	for (size_t i = 0; i < countOfDeadUnits; i++)
	{
		if (deadUnitsForThisRound[i] == unit && unit->areYouAlive() == 0) 
		{
			return true;
		}
	}
	return false;
}

void Arena::clearDeadUnitsForThisRound()
{
	for (size_t i = 0; i < deadUnitsForThisRound.capacity(); i++)
	{
		deadUnitsForThisRound[i] = nullptr;
	}
}

void Arena::clearUnitsOfTwoArmies()
{
	aliveArmy.cleanAllUnits();
	undeadArmy.cleanAllUnits();
}

void Arena::addUnitToAliveArmy(Unit* unit)
{
	if (unit != nullptr && unit->tellTeam() == "Alive")
	{
		aliveArmy.addUnit(unit);
	}
	
}

void Arena::addUnitToUndeadUnit(Unit* unit)
{
	if (unit != nullptr && unit->tellTeam() == "Undead")
	undeadArmy.addUnit(unit);
}

unsigned int Arena::attackOfAlive(unsigned int indexAttacker, unsigned int indexDeffender)
{
	Unit* attacker = aliveArmy.getUnitByNumber(indexAttacker);
	Unit* defender = undeadArmy.getUnitByNumber(indexDeffender);

	if (attacker == nullptr || defender==nullptr||attacker->areYouAlive()==0||defender->areYouAlive()==0)
	{
			std::cout << " Your command is invalid. \n ";	
			return 0;
	}

	defender->getAttackedBy(attacker);
	if (defender->areYouAlive() == 0)
	{
		if (deadUnitsForThisRound.size() == deadUnitsForThisRound.capacity())
		{
			try
			{
				deadUnitsForThisRound.reserve(deadUnitsForThisRound.capacity() * 2);
			}
			catch (...)
			{
				throw "Error";
			}
			for (size_t i = deadUnitsForThisRound.size(); i < deadUnitsForThisRound.capacity(); i++)
			{
				deadUnitsForThisRound.push_back(nullptr);
			}
		}


		for (size_t i = 0; i < deadUnitsForThisRound.capacity(); i++)
		{
			if (deadUnitsForThisRound[i] == nullptr)
			{
				deadUnitsForThisRound[i] = defender;
				return 1;
			}
		}
	}
}

unsigned int Arena::attackOfUndead(unsigned int indexAttacker, unsigned int indexDeffender)
{

	Unit* attacker = undeadArmy.getUnitByNumber(indexAttacker);
	Unit* defender = aliveArmy.getUnitByNumber(indexDeffender);

	if (attacker == nullptr || defender == nullptr || attacker->areYouAlive() == 0 || defender->areYouAlive() == 0)
	{
		std::cout << " Your command is invalid. \n ";
		return 0;
	}

	defender->getAttackedBy(attacker);
	if (defender->areYouAlive() == 0)
	{
		if (deadUnitsForThisRound.size() == deadUnitsForThisRound.capacity())
		{
			try
			{
				deadUnitsForThisRound.reserve(deadUnitsForThisRound.capacity() * 2);
			}
			catch (...)
			{
				throw "Error";
			}
			for (size_t i = deadUnitsForThisRound.size(); i < deadUnitsForThisRound.capacity(); i++)
			{
				deadUnitsForThisRound.push_back(nullptr);
			}
		}


		for (size_t i = 0; i < deadUnitsForThisRound.capacity(); i++)
		{
			if (deadUnitsForThisRound[i] == nullptr)
			{
				deadUnitsForThisRound[i] = defender;
				return 1;
			}
		}
	}
}

void Arena::healOfAlive(unsigned int indexOfHealer, unsigned int indexOfHealed)
{
	Unit* healer = undeadArmy.getUnitByNumber(indexOfHealer);
	Unit* healed = aliveArmy.getUnitByNumber(indexOfHealed);

	if (healer == nullptr || healed == nullptr || healer->areYouAlive() == 0 || healed->areYouAlive() == 0)
	{
		std::cout << " Your command is invalid. \n";
		return;
	}

	healed->healedBy(healer);
}

void Arena::healOfUndead()
{
	unsigned int countOfUndead = undeadArmy.getCount();
	for (size_t i = 0; i < countOfUndead; i++)
	{
		Unit* unit;
		unit = undeadArmy.getUnitByNumber(i);
		if (unit != nullptr  && unit->areYouAlive() == 1 && unit->areYouHealer() == 1)
		{
			for (size_t i = 0; i < countOfUndead; i++)
			{
				Unit* unit2;
				unit2 = undeadArmy.getUnitByNumber(i);
				if (unit2 != nullptr && unit2->areYouAlive() == 1)
				{
					if (rand() % 2 == 1)
					{
						unit2->healedBy(unit);
						break;
					}		
				}
			}
		}
	}
}

void Arena::printHealersFromAlive() const
{
	aliveArmy.printHealers();
}

void Arena::printHealersFromUnead() const
{
	undeadArmy.printHealers();
}

void Arena::printAliveArmy() const
{
	aliveArmy.printAllUnits();
}

void Arena::printUndeadArmy() const
{
	undeadArmy.printAllUnits();
}

void Arena::includeUnitInBattleFieldOfAlive(Unit* unit)
{
	baseOfAlive->addUnits(unit);
	baseOfAlive->sendUnitToArena(unit);
}

void Arena::includeUnitInBattleFieldOfUndead(Unit* unit)
{
	baseOfUndead->addUnits(unit);
	baseOfUndead->sendUnitToArena(unit);
}

void Arena::removeDeadUnitFromTheAlive()
{
	baseOfAlive->removeDeadUnit();
	--deadAliveUnits;
}

void Arena::removeDeadUnitFromTheUndead()
{
	baseOfUndead->removeDeadUnit();
	--deadUndeadUnits;
}

void Arena::reviveUnitFromAlives(unsigned int specialUnit, unsigned int dead)
{
	if (aliveArmy.getUnitByNumber(specialUnit)->areYouReviver() == true && aliveArmy.getUnitByNumber(specialUnit)->areYouAlive() == 1)
	{
		aliveArmy.getUnitByNumber(specialUnit)->giveHeal(deadUnitsForThisRound[dead]);
	}
	else
	{
		std::cout << "You entered invalid command. \n ";
	}
}

void Arena::reviveUnitFromUndead()
{
	unsigned int countOfUndead = undeadArmy.getCount();
	for (size_t i = 0; i < countOfUndead; i++)
	{
		Unit* unit;
		unit = undeadArmy.getUnitByNumber(i);
		if (unit != nullptr && unit->areYouAlive() == 1 && unit->areYouReviver() == 1)
		{
			for (size_t i = 0; i < countOfUndead; i++)
			{
				Unit* unit2;
				unit2 = undeadArmy.getUnitByNumber(i);
				if (unit2 != nullptr && unit2->areYouAlive() == 0)
				{
					if (rand() % 2 == 1)
					{
						unit2->healedBy(unit);
						break;
					}
				}
			}
		}
	}
}

void Arena::giveBonusToAliveTeam()
{
	unsigned int counter = 0;
	unsigned int capacity = aliveArmy.getCapacity();
	Unit* unit;
	for (size_t i = 0; i < capacity; i++)
	{
		unit = aliveArmy.getUnitByIndex(i);
		if (unit != nullptr && unit->areYouAlive() == 1)
		{
			unit->getRoundBonus();
		}
	}
	
}

void Arena::giveBonusToUndead()
{
	unsigned int counter = 0;
	unsigned int capacity = aliveArmy.getCapacity();
	Unit* unit;
	for (size_t i = 0; i < capacity; i++)
	{
		unit = undeadArmy.getUnitByIndex(i);
		if (unit != nullptr && unit->areYouAlive() == 1)
		{
			unit->getRoundBonus();
		}
	}
}

void Arena::spawningUnitsOfUndead()
{
	unsigned int countOfUndead = undeadArmy.getCount();
	for (size_t i = 0; i < countOfUndead; i++)
	{
		Unit* unit;
		unit = undeadArmy.getUnitByNumber(i);
		if (unit != nullptr && unit->areYouAlive() == 1 && unit->areYouSpawner() == 1)
		{
			if (rand() % 2 == 1)
			{
				unit->spawnUnit(this);
			}
		}
	}
}

bool Arena::isThereDeadAliveUnitsThatRound() const
{
	for (size_t i = 0; i < deadUnitsForThisRound.capacity(); i++)
	{
		if (deadUnitsForThisRound[i]!=nullptr && deadUnitsForThisRound[i]->areYouAlive() == 0 && deadUnitsForThisRound[i]->tellTeam() == "Alive")
		{
			return true;
		}
	}
	return false;
}

bool Arena::isThereDeadUndeadUnitsThatRound() const
{
	for (size_t i = 0; i < deadUnitsForThisRound.capacity(); i++)
	{
		if (deadUnitsForThisRound[i] != nullptr && deadUnitsForThisRound[i]->areYouAlive() == 0 && deadUnitsForThisRound[i]->tellTeam() == "Undead")
		{
			return true;
		}
	}
	return false;
}


