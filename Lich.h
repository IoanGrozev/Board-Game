#pragma once
#include "CommanderOfUndead.h"
#include "Arena.h"

class Lich:public CommanderOfUndead
{
public:
	Lich(const std::string& name);
	Lich(const Lich& other);
	Lich& operator=(const Lich& other);
	~Lich();

	virtual void getRoundBonus() override;

	virtual Lich* clone() const override;

	virtual void print() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	virtual const char* tellType() const override;

	static unsigned int getCountOfLich();
	static void activatedMagicOff();
	virtual bool areYouReviver() const override;
	virtual void writeToFile(std::ofstream& file) override;
	virtual void readFromFile(std::ifstream& file) override;

	virtual int getDamage(const Unit* other) const override;


private:
	mutable unsigned int mana;
	static unsigned int countofLich;
	static bool activatedMagic;
};


class LichCreator :public UnitCreator
{
public:
	LichCreator();
	virtual Lich* createUnit(const std::string& name) const override;
	virtual const std::string& getUnitType() const override;
};

