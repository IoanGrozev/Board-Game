#include "BladesDancer.h"
#include <iostream>

const unsigned int HEALTH = 4000;
const unsigned int DAMAGE = 300;
const unsigned int VALUE = 0;
const unsigned int STRIKES_LIVE_OF_SHIELD = 25;

unsigned int BladesDancer::countOfBladeDancers = 0;
BladesDancer::BladesDancer(const std::string& name):CommanderOfAlive(name, HEALTH, DAMAGE, VALUE, ArmorType::MEDIUM, STRIKES_LIVE_OF_SHIELD)
{
}



BladesDancer::BladesDancer(const BladesDancer& other):CommanderOfAlive(other)
{
	++countOfBladeDancers;
}

BladesDancer::~BladesDancer()
{
	--countOfBladeDancers;
}

void BladesDancer::writeToFile(std::ofstream& file)
{
	file << getName() << std::endl;
	file << tellType() << std::endl;
	Unit::writeToFile(file);
}

BladesDancer* BladesDancer::clone() const
{
	return new BladesDancer(*this);
}


void BladesDancer::print() const
{
	std::cout << "Type: " << tellType() << std::endl;
	CommanderOfAlive::print();
	
}

const char* BladesDancer::tellType() const
{
	return "BladeDancer";
}

unsigned int BladesDancer::getCountOfUnitsOfThatType() const
{
	return getCountOfBladeDancers();
}

unsigned int BladesDancer::getCountOfBladeDancers()
{
	return countOfBladeDancers;
}

BladeDancerCreator::BladeDancerCreator() :UnitCreator("BladeDancer",0,1 )
{
}

BladesDancer* BladeDancerCreator::createUnit(const std::string& name) const
{
	if (BladesDancer::getCountOfBladeDancers() == 7)
	{
		return nullptr;
	}
	return new BladesDancer(name);
}

const std::string& BladeDancerCreator::getUnitType() const
{
	return UnitCreator::getUnitType();
}
