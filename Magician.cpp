#include "Magician.h"
#include <iostream>

const unsigned int HEALTH = 325;
const unsigned int DAMAGE = 10;
const unsigned int VALUE = 250;
const unsigned int STRIKES_LIVE_OF_SHIELD = 3;
const unsigned int MANA = 200;


Magician::Magician():AliveUnits(HEALTH, DAMAGE, VALUE, ArmorType::LEATHER, STRIKES_LIVE_OF_SHIELD),mana(MANA)
{
	
}

void Magician::getRoundBonus()
{
	Unit::getRoundBonus();
	mana = std::min(mana + 75, MANA);
}

Magician* Magician::clone() const
{
	return new Magician(*this);
}

void Magician::print() const
{
	std::cout << "Type: " << tellType()<<std::endl;
	AliveUnits::print();
	std::cout << "Mana: " << mana << std::endl;
}

const char* Magician::tellType() const
{
	return "Magician";
}

int Magician::getDamage(const Unit* other) const
{
	if (mana >= 50)
	{
		mana -= 50;
		return Unit::getDamage();
	}
	std::cout << "There is not enought mana.\n";
	return 0;
}

void Magician::readFromFile(std::ifstream& file)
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

MagicianCreator::MagicianCreator():UnitCreator("Magician",250,0)
{
	
}

Magician* MagicianCreator::createUnit() const
{
	return new Magician();
}

 unsigned int MagicianCreator::getValue() const
{
	return value;
}

 const std::string& MagicianCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }

 
