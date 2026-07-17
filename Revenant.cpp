#include "Revenant.h"

const unsigned int HEALTH = 600;


Revenant::Revenant():Zombie(600)
{

}

Revenant* Revenant::clone() const
{
    return new Revenant(*this);
}

const char* Revenant::tellType() const
{
    return "Revenant";
}

RevenantCreator::RevenantCreator():UnitCreator("Revenant",300,0)
{
}

Revenant* RevenantCreator::createUnit() const
{
    return new Revenant();
}

 unsigned int RevenantCreator::getValue() const
{
    return value;
}

 const std::string& RevenantCreator::getUnitType() const
 {
     return UnitCreator::getUnitType();
 }
