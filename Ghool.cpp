#include "Ghool.h"
#include <iostream>

const unsigned int HEALTH = 400;
const unsigned int DAMAGE = 12;
const unsigned int VALUE = 250;
const unsigned int STRIKES_LIVE_OF_SHIELD = 6;

Ghool::Ghool() :UndeadUnits(HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD)
{
}

Ghool* Ghool::clone() const
{
	return new Ghool(*this);
}

void Ghool::print() const
{
	std::cout << "Type: " << tellType()<<std::endl;
	UndeadUnits::print();
}

const char* Ghool::tellType() const
{
	return "Ghool";
}

GhoolCreator::GhoolCreator():UnitCreator("Ghool",250,0)
{
}

Ghool* GhoolCreator::createUnit() const
{
	return new Ghool();
}

 unsigned int GhoolCreator::getValue() const
{
	return value;
}

 const std::string& GhoolCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }
