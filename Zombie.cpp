#include "Zombie.h"
#include <iostream>

const unsigned int HEALTH = 250;
const unsigned int DAMAGE = 15;
const unsigned int VALUE = 300;
const unsigned int STRIKES_LIVE_OF_SHIELD = 0;

Zombie::Zombie() :UndeadUnits(HEALTH, DAMAGE, VALUE, ArmorType::UNARMORED, STRIKES_LIVE_OF_SHIELD)
{
}

Zombie* Zombie::clone() const
{
    return new Zombie(*this);
}

void Zombie::print() const
{
    std::cout << "Type: " << tellType() << std::endl;
    UndeadUnits::print();
    
}

const char* Zombie::tellType() const
{
    return "Zombie";
}



Zombie::Zombie(unsigned int health):UndeadUnits(health, DAMAGE, VALUE, ArmorType::UNARMORED, STRIKES_LIVE_OF_SHIELD)
{
}

ZombieCreator::ZombieCreator():UnitCreator("Zombie",300,0)
{
}

Zombie* ZombieCreator::createUnit() const
{
    return new Zombie();
}

 unsigned int ZombieCreator::getValue() const
{
    return value;
}

 const std::string& ZombieCreator::getUnitType() const
 {
     return UnitCreator::getUnitType();
 }
