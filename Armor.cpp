#include "Armor.h"
#include <iostream>

Armor::Armor(ArmorType arm, unsigned int strHlth):armor(arm)
{
	this->strikesHealth = strHlth;
}



void Armor::takeStrike()
{
	if (strikesHealth > 0)
	{
		--strikesHealth;
	}
}

unsigned int Armor::getStrikesHealth() const
{
	return strikesHealth;
}

ArmorType Armor::getTypeOfArmor() const
{
	return armor;
}

void Armor::print() const
{
	std::cout << "Type of shield: ";
	switch (armor)
	{
	case ArmorType::UNARMORED:std::cout << "Unarmored\n";
		break;
	case ArmorType::LEATHER:std::cout << "Leather\n";
		break;
	case ArmorType::MEDIUM:std::cout << "Medium\n";
		break;
	case ArmorType::HEAVY:std::cout << "Heavy\n";
		break;
	default:
		break;
	}
	std::cout << "Armor can take " << strikesHealth << " strikes\n";
}

void Armor::setArmorStrikesHealth(unsigned int strikesHealth)
{
	this->strikesHealth = strikesHealth;
}


