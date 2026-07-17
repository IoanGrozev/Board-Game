#pragma once
#include "CommanderOfAlive.h"

class Paladin :public CommanderOfAlive
{
public:
	Paladin(const std::string& name);
	Paladin(const Paladin& other);
	Paladin& operator=(const Paladin& other);
	~Paladin();

	virtual void getRoundBonus() override;

	virtual Paladin* clone() const override;

	virtual void print() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	virtual const char* tellType() const override;
	virtual unsigned int giveHeal(const Unit* other) const  override;

	static unsigned int getCountOfPaladin();

	virtual void writeToFile(std::ofstream& file) override;
	virtual void readFromFile(std::ifstream& file) override;
private:
	mutable unsigned int mana;
	static unsigned int countOfPaladin;
};


class PaladinCreator :public UnitCreator
{
public:
	PaladinCreator();
	virtual Paladin* createUnit(const std::string& name) const override;
	virtual const std::string& getUnitType() const override;
};