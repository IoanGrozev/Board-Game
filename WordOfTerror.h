#pragma once
#include "CommanderOfUndead.h"

class WordOfTerror :public CommanderOfUndead
{
public:
	WordOfTerror(const std::string& name);
	WordOfTerror(const WordOfTerror& other);
	WordOfTerror& operator=(const WordOfTerror& other);
	~WordOfTerror();

	virtual void getRoundBonus() override;

	virtual WordOfTerror* clone() const override;

	virtual void spawnUnit(Arena* arena) const;
	virtual void print() const override;
	virtual unsigned int getCountOfUnitsOfThatType() const override;
	virtual const char* tellType() const override;
	virtual bool areYouSpawner() const override;

	static unsigned int getCountOfWordOfTerror();

	virtual void writeToFile(std::ofstream& file) override;
	virtual void readFromFile(std::ifstream& file) override;
private:
	mutable unsigned int mana;
	static unsigned int countOfWordOfTerror;
};


class WordOfTerrorCreator :public UnitCreator
{
public:
	WordOfTerrorCreator();
	virtual WordOfTerror* createUnit(const std::string& name) const override;
	virtual const std::string& getUnitType() const override;
};
