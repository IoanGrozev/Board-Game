#include "Medic.h"
#include <iostream>
const unsigned int HEALTH = 290;
const unsigned int DAMAGE = 2;
const unsigned int VALUE = 150;
const unsigned int STRIKES_LIVE_OF_SHIELD = 0;
const unsigned int MANA = 200;

Medic::Medic():AliveUnits(HEALTH, DAMAGE, VALUE, ArmorType::UNARMORED, STRIKES_LIVE_OF_SHIELD)
{
	this->mana = MANA;
}

void Medic::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana + 75, MANA);
}

Medic* Medic::clone() const
{
	return new Medic(*this);
}

void Medic::print() const
{
	std::cout << "Type: " << tellType() << std::endl;
	AliveUnits::print();
	std::cout << "Mana: " << mana << std::endl;
}

const char* Medic::tellType() const
{
	return "Medic";
}

bool Medic::areYouHealer() const
{
	return true;
}

unsigned int Medic::giveHeal(const Unit* other) const
{
	if (other->getHealth() == 0)
	{
		return 0;
	}
	if (mana >= 100)
	{
		mana -= 100;
		return 100;
	}
	std::cout << "There is not enought mana.\n";
	return 0;
}

void Medic::readFromFile(std::ifstream& file)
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

MedicCreator::MedicCreator():UnitCreator("Medic",150,0)
{
}

Medic* MedicCreator::createUnit() const
{
	return new Medic();
}

unsigned int MedicCreator::getValue() const
{
	return value;
}

const std::string& MedicCreator::getUnitType() const
{
	return UnitCreator::getUnitType();
}

