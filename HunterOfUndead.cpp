#include "HunterOfUndead.h"
#include <iostream>

const unsigned int HEALTH = 2000;
const unsigned int DAMAGE = 75;
const unsigned int VALUE = 0;
const unsigned int STRIKES_LIVE_OF_SHIELD = 17;
const unsigned int MANA = 1500;

unsigned int HunterOfUndead::countOfHunterOfUndead = 0;
HunterOfUndead::HunterOfUndead(const std::string& name) :CommanderOfAlive(name, HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD),mana(MANA)
{
	++countOfHunterOfUndead;
}

HunterOfUndead::HunterOfUndead(const HunterOfUndead& other):CommanderOfAlive(other)
{
	this->mana = other.mana;
	++countOfHunterOfUndead;
}

HunterOfUndead& HunterOfUndead::operator=(const HunterOfUndead& other)
{
	if (this != &other)
	{
		CommanderOfAlive::operator=(other);
		this->mana = other.mana;
	}
	return *this;
}

HunterOfUndead::~HunterOfUndead()
{
	--countOfHunterOfUndead;
}

void HunterOfUndead::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana + 75, MANA);
}

HunterOfUndead* HunterOfUndead::clone() const
{
	return new HunterOfUndead(*this);
}

int HunterOfUndead::getDamage(const Unit* other) const
{
	if (mana >= 1000)
	{	
			if (other->areYouCommander() == 1)
			{
				std::cout << "If you want to use special power press .1 \n ";
				unsigned int i = 0;
				std::cin >> i;
				if (i == 1)
				{
					mana -= 1000;
					return -1;
				}
			}
	}
		return Unit::getDamage();
}

void HunterOfUndead::print() const
{
	std::cout << "Type: " << tellType()<<std::endl;
	CommanderOfAlive::print();
	std::cout << "Mana: " << mana << std::endl;
}

unsigned int HunterOfUndead::getCountOfUnitsOfThatType() const
{
	return getCountOfHunterOfUndead();
}

const char* HunterOfUndead::tellType() const
{
	return "HunterOfUndead";
}

unsigned int HunterOfUndead::getCountOfHunterOfUndead()
{
	return countOfHunterOfUndead;
}

void HunterOfUndead::writeToFile(std::ofstream& file)
{
	file << getName() << std::endl;
	file << tellType() << std::endl;
	Unit::writeToFile(file);
	file << mana << std::endl;
}

void HunterOfUndead::readFromFile(std::ifstream& file)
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

HunterOfUndeadCreator::HunterOfUndeadCreator() :UnitCreator("HunterOfUndead",0,1)
{
}

HunterOfUndead* HunterOfUndeadCreator::createUnit(const std::string& name) const
{
	if (HunterOfUndead::getCountOfHunterOfUndead() == 7)
	{
		return nullptr;
	}
	return new HunterOfUndead(name);
}

const std::string& HunterOfUndeadCreator::getUnitType() const
{
	return UnitCreator::getUnitType();
}


