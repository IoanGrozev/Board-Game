#pragma once
#include "Zombie.h"

class Revenant:public Zombie
{
public:
	Revenant();

	virtual Revenant* clone() const override;

	virtual const char* tellType() const override;
private:
	

};

class RevenantCreator :public UnitCreator
{
public:
	RevenantCreator();
	virtual Revenant* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual  const std::string& getUnitType() const override;

};