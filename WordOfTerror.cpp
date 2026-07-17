#include "WordOfTerror.h"
#include "Ghool.h"
#include "Necromancer.h"

#include <iostream>

const unsigned int HEALTH = 3000;
const unsigned int DAMAGE = 200;
const unsigned int VALUE = 0;
const unsigned int STRIKES_LIVE_OF_SHIELD = 20;
const unsigned int MANA = 2000;

unsigned int WordOfTerror::countOfWordOfTerror = 0;
WordOfTerror::WordOfTerror(const std::string& name) :CommanderOfUndead(name, HEALTH, DAMAGE, VALUE, ArmorType::HEAVY, STRIKES_LIVE_OF_SHIELD),mana(MANA)
{
    ++countOfWordOfTerror;
}

WordOfTerror::WordOfTerror(const WordOfTerror& other):CommanderOfUndead(other)
{
    this->mana = other.mana;
    ++countOfWordOfTerror;
}

WordOfTerror& WordOfTerror::operator=(const WordOfTerror& other)
{
    if (this != &other)
    {
        WordOfTerror::operator=(other);
        this->mana = other.mana;
    }
    return *this;
}

WordOfTerror::~WordOfTerror()
{
    --countOfWordOfTerror;
}

void WordOfTerror::getRoundBonus()
{
    Unit::getRoundBonus();
    mana = std::min(mana + 75, MANA);
}

WordOfTerror* WordOfTerror::clone() const
{
    return new WordOfTerror(*this);
}

void WordOfTerror::spawnUnit(Arena* arena) const
{
    if (mana < 400)
    {
        return;
    }
    unsigned int choise = rand() % 2;
    if (choise == 1)
    {
        Necromancer* necromancer = new(std::nothrow) Necromancer;
        if (necromancer == nullptr)
        {
            return;
        }
        arena->includeUnitInBattleFieldOfUndead(necromancer);
        std::cout << "New necromancer on battlefield. n\ ";
        mana -= 400;
        return;
    }
    if (mana < 500)
    {
        return;
    }
    Ghool* ghool = new(std::nothrow) Ghool;
    if (ghool == nullptr)
    {
        return;
    }
    arena->includeUnitInBattleFieldOfUndead(ghool);
    std::cout << "New necromancer on battlefield. n\ ";
    mana -= 500;

}

void WordOfTerror::print() const
{
    std::cout << "Type: " << tellType() << std::endl;
    CommanderOfUndead::print();
    std::cout << "Mana: " << mana << std::endl;
}

unsigned int WordOfTerror::getCountOfUnitsOfThatType() const
{
    return getCountOfWordOfTerror();
}

const char* WordOfTerror::tellType() const
{
    return "WordOfTerror";
}

bool WordOfTerror::areYouSpawner() const
{
    return true;
}



unsigned int WordOfTerror::getCountOfWordOfTerror()
{
    return countOfWordOfTerror;
}

void WordOfTerror::writeToFile(std::ofstream& file)
{
    file << getName() << std::endl;
    file << tellType() << std::endl;
    Unit::writeToFile(file);
    file << mana << std::endl;
}

void WordOfTerror::readFromFile(std::ifstream& file)
{
    if (!file)
    {
        throw "Error";
    }
    try
    {
        Unit::readFromFile(file);
    }
    catch (...)
    {
        throw "Error";
    }
    char dummy[64];
    file >> dummy;
    if (Unit::checkIsStringIsNumber(dummy) == 0)
    {
        throw "Error";
    }
    unsigned int mana = std::stoi(dummy);
    if (mana < this->mana)
    {
        this->mana = mana;
    }
    if (!file)
    {
        throw "Error";
    }
}

WordOfTerrorCreator::WordOfTerrorCreator():UnitCreator("WordOfTerror",0,1)
{
}

WordOfTerror* WordOfTerrorCreator::createUnit(const std::string& name) const
{
    if (WordOfTerror::getCountOfWordOfTerror() == 7)
    {
        return nullptr;
    }
    return new WordOfTerror(name);
}

const std::string& WordOfTerrorCreator::getUnitType() const
{
    return UnitCreator::getUnitType();
}


