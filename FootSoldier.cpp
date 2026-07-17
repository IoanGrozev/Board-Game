#include "FootSoldier.h"
#include <iostream>

const unsigned int HEALTH = 420;
const unsigned int DAMAGE = 7;
const unsigned int VALUE = 250;
const unsigned int STRIKES_LIVE_OF_SHIELD = 8;

FootSoldier::FootSoldier():AliveUnits(HEALTH, DAMAGE, VALUE,ArmorType::MEDIUM, STRIKES_LIVE_OF_SHIELD)
{
}

FootSoldier* FootSoldier::clone() const
{
    return new FootSoldier(*this);
}



void FootSoldier::print() const
{
    std::cout << "Type: " << tellType()<<std::endl;
    AliveUnits::print();
}

const char* FootSoldier::tellType() const
{
    return "FootSoldier";
}

FootSoldierCreator::FootSoldierCreator():UnitCreator("FootSoldier",250,0)
{
}

FootSoldier* FootSoldierCreator::createUnit() const
{
    return new FootSoldier();
}

 unsigned int FootSoldierCreator::getValue() const
{
    return value;
}

 const std::string& FootSoldierCreator::getUnitType() const
 {
     return UnitCreator::getUnitType();
 }
