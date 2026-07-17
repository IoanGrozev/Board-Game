#pragma once
#include "UndeadUnits.h"


class Zombie: public UndeadUnits
{
public:
	Zombie();
	
	virtual Zombie* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;

protected:
	Zombie(unsigned int health);

private:
};

class ZombieCreator:public UnitCreator
{
public:
	ZombieCreator();
	virtual Zombie* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};

