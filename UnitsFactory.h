#pragma once
#include "Unit.h"
#include <vector>
#include <string>

class UnitsFactory
{
public:   
    ~UnitsFactory();
    UnitsFactory();
    void registerUnit(const UnitCreator* creator);
    Unit* createUnit(const std::string&,unsigned int& money);
    Unit* createUnit(unsigned int number, unsigned int& gold);
    Unit* createCommander(const std::string&, const std::string&);
    void removeComanderFactories();
    unsigned int getCount() const;
    

private:
    UnitsFactory(const UnitsFactory&) = delete;
    UnitsFactory& operator=(const UnitsFactory&) = delete;

    const  UnitCreator* getCreator(const std::string& str, unsigned int& money) const;
    

    std::vector<const UnitCreator*> creators;
    unsigned int count;

};

