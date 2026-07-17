#include "UnitsFactory.h"



void UnitsFactory::registerUnit(const UnitCreator* creator)
{
    if (creators.capacity() == count)
    {
        try
        {
            creators.reserve(creators.capacity()*2);
        }
        catch (...)
        {
            throw "Error";
        }
        for (size_t i = count; i < creators.capacity(); i++)
        {
            creators[i] = nullptr;
        }
    }
    for (size_t i = 0; i < creators.capacity(); i++)
    {
        if (creators[i] == nullptr)
        {
            creators[i] = creator;
            ++count;
            return;
        }
    }
    
}



Unit* UnitsFactory::createUnit(const std::string& type, unsigned int& money)
{
    const UnitCreator* crt = getCreator(type,money);
    if (crt) {

        return crt->createUnit();
    }
    else {
        return nullptr;
    }
}

Unit* UnitsFactory::createUnit(unsigned int number,unsigned int& gold)
{
    if (number >= count)
    {
        return nullptr;
    }
    unsigned int counter = number;
    for (size_t i = 0; i < creators.capacity(); i++)
    {
        if (counter == 0 && creators[i] != nullptr)
        {
            if (creators[i]->getValue() <= gold)
            {
                try
                {
                    gold -= creators[i]->getValue();
                    return creators[i]->createUnit();
                }
                catch (const std::exception&)
                {
                    throw "Error";
                }
            }
            else
            {
                return nullptr;
            }
        }
        if (creators[i] != nullptr)
        {
            --counter;
        }
    }
}

Unit* UnitsFactory::createCommander(const std::string& type, const std::string& name)
{
    unsigned int money = 0;
    const UnitCreator* crt = getCreator(type,money);
    if (crt) {

        return crt->createUnit(name);
    }
    else {
        return nullptr;
    }
}

void UnitsFactory::removeComanderFactories()
{
  
    for (size_t i = 0; i < creators.size(); i++)
    {
        if (creators[i] != nullptr && creators[i]->isComanderFactory() == 1)
        {
            delete creators[i];
            creators[i] = nullptr;  
            --count;
        }
    }
}

unsigned int UnitsFactory::getCount() const
{
    return count;
}

UnitsFactory::~UnitsFactory()
{
    for (size_t i = 0; i < count; i++)
    {
        delete creators[i];
    }
    creators.clear();
}

UnitsFactory::UnitsFactory()
{
    try
    {
        creators.reserve(16);
    }
    catch (...)
    {
        throw "Error";
    }
    for (size_t i = 0; i < 16; i++)
    {
        creators.push_back(nullptr);
    }
    count = 0;
}

const UnitCreator* UnitsFactory::getCreator(const std::string& str,  unsigned int& money) const
{
    for (int i = 0; i < count; ++i)
    {
        if (creators[i] != nullptr && (creators[i]->getUnitType() == str) && money >= creators[i]->getValue())
        {
            money -= creators[i]->getValue();
            return creators[i];
        }
    }
    return nullptr;
}
