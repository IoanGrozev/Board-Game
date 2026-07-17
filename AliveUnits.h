#pragma once
#include "Unit.h"


class AliveUnits:public Unit
{
public:
	AliveUnits(unsigned int health, unsigned int damage, unsigned int value, ArmorType arm, unsigned int strikesHealth);
	AliveUnits(const AliveUnits& other);
	AliveUnits& operator=(const AliveUnits& other) = default;
	virtual ~AliveUnits() override;

	virtual void print() const override;
	virtual const char* tellTeam() const override;	
	virtual bool areYouCommander() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	static unsigned int getCountOfAliveUnits();

private:
	static unsigned int countOfAliveUnits;
};

