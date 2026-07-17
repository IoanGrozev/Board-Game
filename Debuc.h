#pragma once
#include "Zombie.h"

class Debuc:public Zombie
{
public:
	Debuc();

	virtual Debuc* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;
	virtual  int getDamage(const Unit* other) const override;

private:
 	mutable unsigned int mana;
};

class DebucCreator :public UnitCreator
{
public:
	DebucCreator();
	virtual Debuc* createUnit() const override;
	virtual unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};