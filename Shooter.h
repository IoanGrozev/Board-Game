#pragma once
#include "AliveUnits.h"


class Shooter:public AliveUnits
{
public:
	Shooter();

	virtual Shooter* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;

};

class ShooterCreator :public UnitCreator
{
public:
	ShooterCreator();
	virtual Shooter* createUnit() const override;
	virtual unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};