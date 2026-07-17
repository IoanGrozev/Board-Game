#include "DeadKnight.h"
#include <iostream>

const unsigned int HEALTH = 2500;
const unsigned int DAMAGE = 150;
const unsigned int VALUE = 0;
const unsigned int STRIKES_LIVE_OF_SHIELD = 15;
const unsigned int MANA = 1000;


unsigned int DeadKnight::countOfDeadKnights = 0;
DeadKnight::DeadKnight(const std::string& name):CommanderOfUndead(name, HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD),mana(MANA)
{
	++countOfDeadKnights;
}

DeadKnight::DeadKnight(const DeadKnight& other):CommanderOfUndead(other)
{
	this->mana = other.mana;
	++countOfDeadKnights;
}

DeadKnight& DeadKnight::operator=(const DeadKnight& other)
{
	if (this != &other)
	{
		CommanderOfUndead::operator=(other);
		this->mana = other.mana;
	}
	return *this;
}

DeadKnight::~DeadKnight()
{
	--countOfDeadKnights;
}

void DeadKnight::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana+75,MANA);
}

DeadKnight* DeadKnight::clone() const
{
	return new DeadKnight(*this);
}



void DeadKnight::print() const
{
	std::cout << "Type: " << tellType()<<std::endl;
	CommanderOfUndead::print();
	std::cout << "Mana: " << mana << std::endl;
}

unsigned int DeadKnight::getCountOfUnitsOfThatType() const
{
	return getCountOfDeadKnight();
}

const char* DeadKnight::tellType() const
{
	return "DeadKnight";
}

unsigned int DeadKnight::giveHeal(const Unit* other) const
{
	if (mana >= 350 && other->areYouAlive()==false)
	{
		mana -= 350;
		return other->getMaxHealth();
	}
	std::cout << "There is not enought mana.\n";
	return 0;
}

void DeadKnight::writeToFile(std::ofstream& file)
{
	file << getName()<<std::endl;
	file << tellType() << std::endl;
	Unit::writeToFile(file);
	file << mana << std::endl;
}

void DeadKnight::readFromFile(std::ifstream& file)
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

unsigned int DeadKnight::getCountOfDeadKnight()
{
	return countOfDeadKnights;
}

DeadKnightCreator::DeadKnightCreator():UnitCreator("DeadKnight",0,1)
{
}

DeadKnight* DeadKnightCreator::createUnit(const std::string& name) const
{
	if (DeadKnight::getCountOfDeadKnight() == 7)
	{
		return nullptr;
	}
	return new DeadKnight(name);
}

const std::string& DeadKnightCreator::getUnitType() const
{
	return UnitCreator::getUnitType();
}


