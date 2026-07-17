#include "Lich.h"
#include "Skelet.h"
#include "Arena.h"
#include <iostream>

const unsigned int HEALTH = 1500;
const unsigned int DAMAGE = 100;
const unsigned int VALUE = 0;
const unsigned int STRIKES_LIVE_OF_SHIELD = 15;
const unsigned int MANA = 1000;

unsigned int Lich::countofLich = 0;
bool Lich::activatedMagic = false;
Lich::Lich(const std::string& name):CommanderOfUndead(name,HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD)
{
	this->mana = MANA;
	++countofLich;
}

Lich::Lich(const Lich& other):CommanderOfUndead(other)
{
	this->mana = other.mana;
	++countofLich;
}

Lich& Lich::operator=(const Lich& other)
{
	if (this != &other)
	{
		CommanderOfUndead::operator=(other);
		this->mana = other.mana;
	}
	return *this;
}

Lich::~Lich()
{
	--countofLich;
}

void Lich::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana + 75, MANA);
}

Lich* Lich::clone() const
{
	return new Lich(*this);
}

void Lich::print() const
{
	std::cout << "Type: " << tellType()<<std::endl;
	CommanderOfUndead::print();
	std::cout << "Mana: " << mana << std::endl;
}

unsigned int Lich::getCountOfUnitsOfThatType() const
{
	return getCountOfLich();
}

const char* Lich::tellType() const
{
	return "Lich";
}



unsigned int Lich::getCountOfLich()
{
	return countofLich;
}

void Lich::activatedMagicOff()
{
	activatedMagic = 0;
}

bool Lich::areYouReviver() const
{
	return true;
}

void Lich::writeToFile(std::ofstream& file)
{
	file << getName() << std::endl;
	file << tellType() << std::endl;
	Unit::writeToFile(file);
	file << mana << std::endl;
}

void Lich::readFromFile(std::ifstream& file)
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

int Lich::getDamage(const Unit* other) const
{
	if (rand() % 2 == 1 && activatedMagic == 0 && countofLich > 0 && Arena::getArena()->isThereDeadAliveUnitsThatRound())
	{
		Skelet* skelet = new(std::nothrow) Skelet;
		if (skelet != nullptr)
		{
			Arena::getArena()->includeUnitInBattleFieldOfUndead(skelet);
		}
	}	
	return Unit::getDamage();
}



		


LichCreator::LichCreator() :UnitCreator("Lich",0,1)
{
}

Lich* LichCreator::createUnit(const std::string& name) const
{
	if (Lich::getCountOfLich() == 7)
	{
		return nullptr;
	}
	return new Lich(name);
}

const std::string& LichCreator::getUnitType() const
{
	return UnitCreator::getUnitType();
}


