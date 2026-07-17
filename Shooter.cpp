#include "Shooter.h"
#include <iostream>

const unsigned int HEALTH = 535;
const unsigned int DAMAGE = 10;
const unsigned int VALUE = 300;
const unsigned int STRIKES_LIVE_OF_SHIELD = 3;

Shooter::Shooter():AliveUnits(HEALTH, DAMAGE, VALUE, ArmorType::MEDIUM, STRIKES_LIVE_OF_SHIELD)
{
}

Shooter* Shooter::clone() const
{
	return new Shooter(*this);
}

void Shooter::print() const
{
	std::cout << "Type: " << tellType() << std::endl;
	AliveUnits::print();
}

const char* Shooter::tellType() const
{
    return "Shooter";
}

ShooterCreator::ShooterCreator():UnitCreator("Shooter",300,0)
{
}

Shooter* ShooterCreator::createUnit() const
{
	return new Shooter();
}

 unsigned int ShooterCreator::getValue() const
{
	return value;
}

 const std::string& ShooterCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }
