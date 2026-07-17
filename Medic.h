#pragma once
#include "AliveUnits.h"

class Medic:public AliveUnits
{
	public:
		Medic();

		virtual void getRoundBonus() override;

		virtual Medic* clone() const override;

		virtual void print() const override;
		virtual const char* tellType() const override;
		virtual bool areYouHealer() const override;
		virtual unsigned int giveHeal(const Unit* other) const override;
		virtual void readFromFile(std::ifstream& file) override;

    private:
		mutable unsigned int mana;

};

class MedicCreator :public UnitCreator
{
public:
	MedicCreator();
	virtual Medic* createUnit() const override;
	virtual unsigned int getValue() const;
	virtual const std::string& getUnitType() const override;

};
