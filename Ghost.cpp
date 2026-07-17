#include "Ghost.h"
#include <iostream>

const unsigned int HEALTH = 0;
const unsigned int DAMAGE = 0;
const unsigned int VALUE = 600;
const unsigned int STRIKES_LIVE_OF_SHIELD = 0;

Ghost::Ghost():UndeadUnits(HEALTH, DAMAGE, VALUE, ArmorType::UNARMORED, STRIKES_LIVE_OF_SHIELD)
{
    activatedMagic = false;
}

Ghost* Ghost::clone() const
{
    return new Ghost(*this);
}

void Ghost::print() const
{
    std::cout << "Type: " << tellType()<<std::endl;
    UndeadUnits::print();
}

const char* Ghost::tellType() const
{
    return "Ghost";
}

bool Ghost::areYouHealer() const
{
    return true;
}

unsigned int Ghost::giveHeal(const Unit* other) const
{
    if (other->getHealth() == 0)
    {
        return 0;
    }
    if (activatedMagic == false)
    {
        activatedMagic = true;
        return 250;
    }
    return 0;
}

bool Ghost::areYouAlive() const
{
    if (getHealth() == 0 && activatedMagic == 1)
    {
        return false;
    }
    return true;
}

GhostCreator::GhostCreator():UnitCreator("Ghost",600,0)
{
    this->value = 600;
}

Ghost* GhostCreator::createUnit() const
{
    return new Ghost();
}

 unsigned int GhostCreator::getValue() const
{
    return value;
}

 const std::string& GhostCreator::getUnitType() const
 {
     return UnitCreator::getUnitType();
 }
