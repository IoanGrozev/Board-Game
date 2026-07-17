#pragma once

enum class ArmorType
{
	UNARMORED = 0,
	LEATHER = 25, 
	MEDIUM = 50, 
	HEAVY = 75 
};

class Armor
{
public:
	Armor(ArmorType armor, unsigned int strikesHealth);
	void takeStrike();
	unsigned int getStrikesHealth() const;
	ArmorType getTypeOfArmor() const;

	void print() const;
	void setArmorStrikesHealth(unsigned int strikesHealth);
private:
  	ArmorType armor;
	unsigned int strikesHealth;

};

