#pragma once

#include <cstdint>
#include <fstream>
#include "endianness.hpp"
#include <iostream>

struct Resources
{
public:
    std::int64_t people = 100;  
    std::int64_t food = 2800; 
    std::int64_t land = 1000;
    std::int64_t diedPrec = 0;

private:
    bool save( std::ofstream* stream ) const
    {
        return writeBigEndian( *stream, people ) &&
               writeBigEndian( *stream, food ) &&
               writeBigEndian( *stream, land ) &&
               writeBigEndian( *stream, diedPrec );
    }

    bool load( std::ifstream* stream )
    {
        decltype( people ) loadedPeople = 0;
        decltype( food ) loadedFood = 0;
        decltype( land ) loadedLand = 0;
        decltype( diedPrec ) loadedDied = 0;
        if ( !readBigEndian( *stream, loadedPeople ) ||
             !readBigEndian( *stream, loadedFood ) ||
             !readBigEndian( *stream, loadedLand ) ||
             !readBigEndian( *stream, loadedDied ) )
            return false;
        people = loadedPeople;
        food = loadedFood;
        land = loadedLand;
        diedPrec = loadedDied;
        return true;
    }

    friend struct GameState;
};