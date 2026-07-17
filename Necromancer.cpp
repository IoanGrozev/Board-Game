#include "Necromancer.h"
#include "Skelet.h"
#include <iostream>


const unsigned int HEALTH = 300;
const unsigned int DAMAGE = 4;
const unsigned int VALUE = 400;
const unsigned int STRIKES_LIVE_OF_SHIELD = 0;
const unsigned int MANA = 200;

Necromancer::Necromancer() :UndeadUnits(HEALTH, DAMAGE, VALUE, ArmorType::UNARMORED, STRIKES_LIVE_OF_SHIELD)
{
	this->mana = MANA;
}

void Necromancer::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana + 75, MANA);
}

Necromancer* Necromancer::clone() const
{
	return new Necromancer(*this);
}

void Necromancer::print() const
{
	std::cout << "Type " << tellType() << std::endl;
	UndeadUnits::print();
	std::cout << "Mana: " << mana <<std::endl;
}

const char* Necromancer::tellType() const
{
	return "Necromancer";
}

bool Necromancer::areYouSpawner() const
{
	return true;
}

void Necromancer::spawnUnit(Arena* arena) const
{
	if (mana >= 150)
	{
		for (size_t i = 0; i < 3; i++)
		{
			if (arena->getDeadAliveUnits() == 0)
			{
				return;
			}
			Skelet* skeleton = new(std::nothrow) Skelet;
			if (skeleton == nullptr)
			{
				return;
			}
			arena->removeDeadUnitFromTheAlive();
			arena->includeUnitInBattleFieldOfUndead(skeleton);
			std::cout << "New skeleton on battlefield. n\ ";
		}
		mana -= 150;
	}
}

void Necromancer::readFromFile(std::ifstream& file)
{
	if (!file)
	{
		throw "Error";
	}
	try
	{
		Unit::readFromFile(file);
	}
	catch (...)
	{
		throw "Error";
	}
	char dummy[64];
	file >> dummy;
	if (Unit::checkIsStringIsNumber(dummy) == 0)
	{
		throw "Error";
	}
	unsigned int mana = std::stoi(dummy);
	if (mana < this->mana)
	{
		this->mana = mana;
	}
	if (!file)
	{
		throw "Error";
	}
}

NecromancerCreator::NecromancerCreator():UnitCreator("Necromancer",400,0)
{

}

Necromancer* NecromancerCreator::createUnit() const
{
	return new Necromancer();
}

 unsigned int NecromancerCreator::getValue() const
{
	return value;
}

 const std::string& NecromancerCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }

 
