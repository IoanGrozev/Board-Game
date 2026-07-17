#pragma once
#include "AliveUnits.h"

class Magician:public AliveUnits
{
    public:
		Magician();

		virtual void getRoundBonus() override;

		virtual Magician* clone() const override;

		virtual void print() const override;
		virtual const char* tellType() const override;
		virtual  int getDamage(const Unit* other) const override;
		virtual void readFromFile(std::ifstream& file) override;

	private:
		mutable unsigned int mana;
};

class MagicianCreator :public UnitCreator
{
public:
	MagicianCreator();
	virtual Magician* createUnit() const override;
	virtual  unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;
};