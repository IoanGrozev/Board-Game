#include "Debuc.h"
#include <iostream>
const unsigned int MANA = 300;


Debuc::Debuc():Zombie()
{
	this->mana = MANA;
}

Debuc* Debuc::clone() const
{
	return new Debuc(*this);
}



void Debuc::print() const
{
	std::cout << "Type: " << tellType()<<std::endl;
	UndeadUnits::print();
	std::cout << "Mana: " << mana << std::endl;
}

const char* Debuc::tellType() const
{
	return "Debuc";
}

int Debuc::getDamage(const Unit* other) const
{
	if (mana >= 150)
	{
		mana -= 150;
		return Unit::getDamage();
	}
	std::cout << "There is not enought mana.\n";
	return 0;
}

DebucCreator::DebucCreator():UnitCreator("Debuc",300,0)
{

}

Debuc* DebucCreator::createUnit() const
{
	return new Debuc();
}

 unsigned int DebucCreator::getValue() const
{
	return value;
}

 const std::string& DebucCreator::getUnitType() const
 {
	 return UnitCreator::getUnitType();
 }
