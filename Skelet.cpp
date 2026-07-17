#include "Skelet.h"
#include <iostream>
const unsigned int HEALTH = 500;
const unsigned int DAMAGE = 5;
const unsigned int VALUE = 100;
const unsigned int STRIKES_LIVE_OF_SHIELD = 8;

Skelet::Skelet():UndeadUnits(HEALTH, DAMAGE, VALUE, ArmorType::MEDIUM, STRIKES_LIVE_OF_SHIELD)
{
}

Skelet* Skelet::clone() const
{
	return new Skelet(*this);
}

void Skelet::print() const
{
	std::cout << "Type: " << tellType() << std::endl;
	UndeadUnits::print();
}

const char* Skelet::tellType() const
{
    return "Skelet";
}



SkeletCreator::SkeletCreator():UnitCreator("Skelet",100,0)
{
	
}

Skelet* SkeletCreator::createUnit() const
{
	return new Skelet();
}

 unsigned int SkeletCreator::getValue() const
{
	return value;
}

 const std::string& SkeletCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }
