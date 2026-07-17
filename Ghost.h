#pragma once
#include "UndeadUnits.h"

class Ghost :public UndeadUnits
{
public:
	Ghost();

	virtual Ghost* clone() const override;

	virtual void print() const override;
	virtual const char* tellType() const override;
	virtual bool areYouHealer() const override;
	virtual unsigned int giveHeal(const Unit* other) const  override;
	virtual bool areYouAlive() const override;

private:
	mutable bool activatedMagic;
};

class GhostCreator :public UnitCreator
{
public:
	GhostCreator();
	virtual Ghost* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;

};
