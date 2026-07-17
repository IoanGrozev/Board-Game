#include "Paladin.h"
#include <iostream>

const unsigned int HEALTH = 5000;
const unsigned int DAMAGE = 250;
const unsigned int VALUE = 0;
const unsigned int STRIKES_LIVE_OF_SHIELD = 20;
const unsigned int MANA = 3000;

unsigned int Paladin::countOfPaladin = 0;
Paladin::Paladin(const std::string& name) :CommanderOfAlive(name, HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD), mana(MANA)
{
	++countOfPaladin;
}

Paladin::Paladin(const Paladin& other):CommanderOfAlive(other)
{
	this->mana = other.mana;
	++countOfPaladin;
}

Paladin& Paladin::operator=(const Paladin& other)
{
	if (this != &other)
	{
		CommanderOfAlive::operator=(other);
		this->mana = other.mana;
	}
	return *this;
}

Paladin::~Paladin()
{
	--countOfPaladin;
}

void Paladin::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana + 75, MANA);
}

Paladin* Paladin::clone() const
{
	return new Paladin(*this);
}



void Paladin::print() const
{
	std::cout << "Type: " << tellType() << std::endl;
	CommanderOfAlive::print();
	std::cout << "Mana: " << mana << std::endl;
}

unsigned int Paladin::getCountOfUnitsOfThatType() const
{
	return getCountOfPaladin();
}

const char* Paladin::tellType() const
{
	return "Paladin";
}

unsigned int Paladin::giveHeal(const Unit* other) const
{
	if (other->areYouAlive() == 0)
	{
		return other->getMaxHealth();
	}
	else
	{
		if (mana >= 500)
		{
			return other->getMaxHealth() - other->getHealth();
			mana -= 500;
		}
	}
	return 0;
}

unsigned int Paladin::getCountOfPaladin()
{
	return countOfPaladin;
}

void Paladin::writeToFile(std::ofstream& file)
{
	file << getName() << std::endl;
	file << tellType() << std::endl;
	Unit::writeToFile(file);
	file << mana << std::endl;
}

void Paladin::readFromFile(std::ifstream& file)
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

PaladinCreator::PaladinCreator():UnitCreator("Paladin",0,1)
{
}

Paladin* PaladinCreator::createUnit(const std::string& name) const
{
	if (Paladin::getCountOfPaladin() == 7)
	{
		return nullptr;
	}
	return new Paladin(name);
}

const std::string& PaladinCreator::getUnitType() const
{
	return UnitCreator::getUnitType();
}


