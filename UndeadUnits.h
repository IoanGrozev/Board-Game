#pragma once
#include "Unit.h"


class UndeadUnits :public Unit
{
public:
	UndeadUnits(unsigned int health, unsigned int damage, unsigned int value, ArmorType arm, unsigned int strikesHealth);
	UndeadUnits(const UndeadUnits& other);
	UndeadUnits& operator=(const UndeadUnits& other) = default;
	virtual ~UndeadUnits() override;
	
	virtual void print() const override;
	virtual const char* tellTeam() const override;
	virtual bool areYouCommander() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	static unsigned int getCountOfUndeadUnits();

private:
	static unsigned int countOfUndeadUnits;
};

