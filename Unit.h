#pragma once
#include "Armor.h"
#include <string>
#include <fstream>

class Arena;

class Unit
{
public:
	Unit(unsigned int health, unsigned int damage, unsigned int value, ArmorType arm, unsigned int strikesHealth); 
	virtual ~Unit() = 0;

	void healedBy(const Unit* other);
	virtual void getRoundBonus();

	virtual const std::string& getName() const;
	unsigned int getHealth() const;
	unsigned int getMaxHealth() const;
	unsigned int getValue() const;
	unsigned int getArmorStrikesHealth() const;

    virtual void getAttackedBy(const Unit* other);
	

	virtual Unit* clone() const = 0;
	virtual unsigned int getDamage() const;
	virtual void print() const;
	virtual bool areYouAlive() const;
	virtual unsigned int giveHeal(const Unit* other) const;
	virtual int getDamage(const Unit* other) const;
	virtual const char* tellTeam() const = 0;
	virtual const char* tellType() const = 0;
	virtual bool areYouCommander() const = 0;
	virtual bool areYouHealer() const;
	virtual bool areYouReviver() const;
	virtual bool areYouSpawner() const;
	virtual unsigned int getCountOfUnitsOfThatType() const = 0;
	virtual void spawnUnit(Arena* arena) const;


	virtual void writeToFile(std::ofstream& file);
	virtual void readFromFile(std::ifstream& file);
	static bool checkIsStringIsNumber(const char* text);

private:
	Armor armor;
	unsigned int health;
	unsigned int maxHealth;
	unsigned int damage;
    unsigned int value;
};

class UnitCreator
{
public:
	UnitCreator(const std::string type, unsigned int value, bool isCommander);   
	virtual ~UnitCreator() = default;  
	virtual const std::string& getUnitType() const = 0;

	virtual unsigned int getValue() const;
	virtual bool isComanderFactory() const;
	virtual Unit* createUnit() const;
	virtual Unit* createUnit(const std::string& name) const;

protected:	
	std::string type;
	unsigned int value;
	bool isCommander;
};