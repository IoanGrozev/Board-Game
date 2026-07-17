#pragma once
#include "CommanderOfUndead.h"

class DeadKnight :public CommanderOfUndead
{
public:
	DeadKnight(const std::string& name);
	DeadKnight(const DeadKnight& other);
	DeadKnight& operator=(const DeadKnight& other);
	~DeadKnight();

	virtual void getRoundBonus() override;

	virtual DeadKnight* clone() const override;

	virtual void print() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	virtual const char* tellType() const override;
	virtual unsigned int giveHeal(const Unit* other) const  override;
	virtual void writeToFile(std::ofstream& file) override;
	virtual void readFromFile(std::ifstream& file) override;

	static unsigned int getCountOfDeadKnight();
private:
	mutable unsigned int mana;
	static unsigned int countOfDeadKnights;
};

class DeadKnightCreator :public UnitCreator
{
public:
	DeadKnightCreator();
	virtual DeadKnight* createUnit(const std::string& name) const override;
	virtual const std::string& getUnitType() const override;
};