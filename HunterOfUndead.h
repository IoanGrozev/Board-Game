#pragma once
#include "CommanderOfAlive.h"

class HunterOfUndead:public CommanderOfAlive
{
public:
	HunterOfUndead(const std::string& name);
	HunterOfUndead(const HunterOfUndead& other);
	HunterOfUndead& operator=(const HunterOfUndead& other);
	~HunterOfUndead();

	virtual void getRoundBonus() override;

	virtual HunterOfUndead* clone() const override;

	virtual int getDamage(const Unit* other) const  override;
	virtual void print() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	virtual const char* tellType() const override;

	static unsigned int getCountOfHunterOfUndead();

	virtual void writeToFile(std::ofstream& file) override;
	virtual void readFromFile(std::ifstream& file) override;
private:
	mutable unsigned int mana;
	static unsigned int countOfHunterOfUndead;
};

class HunterOfUndeadCreator :public UnitCreator
{
public:
	HunterOfUndeadCreator();
	virtual HunterOfUndead* createUnit(const std::string& name) const override;
	virtual const std::string& getUnitType() const override;
};