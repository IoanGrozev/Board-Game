#include "Unit.h"
#include <iostream>
#include <string>

Unit::Unit(unsigned int health, unsigned int damage, unsigned int val, ArmorType arm, unsigned int strikesHealth):
	armor(arm,strikesHealth),value(val)
{
	this->maxHealth = health;
	this->health = health;
	this->damage = damage;
}

Unit::~Unit()
{
}




const std::string& Unit::getName() const
{
	return "";
}

unsigned int Unit::getHealth() const
{
	return health;
}

unsigned int Unit::getMaxHealth() const
{
	return maxHealth;
}

unsigned int Unit::getDamage() const
{
	return damage;
}

void Unit::healedBy(const Unit* other) 
{   
	health += other->giveHeal(this);
	if (health > maxHealth)
	{
		health = maxHealth;
	}
}

void Unit::getRoundBonus()
{
	health = std::min(maxHealth,health+100);
	
}

int Unit::getDamage(const Unit* other)  const
{
	return getDamage();
}

bool Unit::areYouHealer() const
{
	return false;
}

bool Unit::areYouReviver() const
{
	return false;
}

bool Unit::areYouSpawner() const
{
	return false;
}

void Unit::spawnUnit(Arena* arena) const
{
	return ;
}

void Unit::writeToFile(std::ofstream& file)
{
	if (!file)
	{
		throw "Error";
	}
	file << health<<std::endl;
	file << getArmorStrikesHealth()<<std::endl;
	if (!file)
	{
		throw "Error";
	}
}

void Unit::readFromFile(std::ifstream& file)
{
	if (!file)
	{
		throw "Error";
	}
	unsigned int health;
	unsigned int armorStrikes;
	char dummy[64];
	file >> dummy;
	if (Unit::checkIsStringIsNumber(dummy) == 0)
	{
		throw "Error";
	}
	health = std::stoi(dummy);
	file >> dummy;
	if (Unit::checkIsStringIsNumber(dummy) == 0)
	{
		throw "Error";
	}
	armorStrikes = std::stoi(dummy);
	if (health < this->maxHealth)
	{
		this->health = health;
	}
	if (armorStrikes < this->getArmorStrikesHealth())
	{
		this->armor.setArmorStrikesHealth(armorStrikes);
	}
	if (!file)
	{
		throw "Error";
	}
}

bool Unit::checkIsStringIsNumber(const char* text)
{
	unsigned int i = 0;
	while (text[i] != '\0')
	{
		if (text[i] < '0' || text[i]>'9')
		{
			return false;
		}
		++i;
	}
	return true;
}


unsigned int Unit::getValue() const
{
	return value;
}

unsigned int Unit::getArmorStrikesHealth() const
{
	return armor.getStrikesHealth();
}

void Unit::getAttackedBy(const Unit* other)
{
	 int damage = other->getDamage(this);

	 if (damage == -1)
	 {
		 health = 0;
		 return;
	 }

	if (armor.getStrikesHealth() > 0)
	{
		double percentage = (double)armor.getTypeOfArmor() / 100.0;
		if (health <= damage - (damage * percentage))
		{

			health = 0;
			armor.takeStrike();
			return;
		}
		health -= damage - (damage * percentage);
		armor.takeStrike();
		return;
	}
	if (health <= damage)
	{

		health = 0;
		return;
	}

	health -= damage ;
	return;
	
}

void Unit::print() const
{
	std::cout << "Health: " << health << std::endl;
	std::cout << "Damage: " << damage << std::endl;
	armor.print();
	std::cout << "Value: " << value << std::endl;
}

bool Unit::areYouAlive() const
{
	if (getHealth() == 0)
	{
		return false;
	}
	return true;
}

unsigned int Unit::giveHeal(const Unit* other) const
{
	return 0;
}





UnitCreator::UnitCreator(const std::string type, unsigned int value, bool isCommander)
{
	this->type = type;
	this->value = value;
	this->isCommander = isCommander;
}

const std::string& UnitCreator::getUnitType() const
{
	return this->type;
}



unsigned int UnitCreator::getValue() const
{
	return 0;
}

bool UnitCreator::isComanderFactory() const
{
	return isCommander;
}

Unit* UnitCreator::createUnit() const
{
	return nullptr;
}

Unit* UnitCreator::createUnit(const std::string& name)  const
{
	return nullptr;
}


