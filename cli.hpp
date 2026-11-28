#pragma once

#include <cstdint>
#include <iostream>
#include <limits>

inline void error( const char* text )
{
    std::cout << text << " Нажмите Enter, чтобы продолжить... \a" << std::endl;

    std::string dump;
    std::getline( std::cin, dump );
}

inline std::uint64_t requestInteger( const char* text, std::uint64_t min, std::uint64_t max )
{
    while ( true )
    {
        std::cout << text << " (от " << min << " до " << max << ") " << std::flush;

        std::uint64_t retval = -1;
        std::cin >> retval;
        if ( !std::cin )
        {
            std::cin.clear();
            std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );
            error( "Не удалось прочитать значение, повторите ввод." );
            continue;
        }

        if ( min <= retval && retval <= max )
            return retval;

        error( "Введено некорректное значение, повторите ввод." );
    }
}

inline bool requestBool( const char* text )
{
    while ( true )
    {
        std::cout << text << " (y/n) " << std::flush;
        
        char value = 0;
        std::cin >> value;
        if ( !std::cin )
        {
            std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );
            std::cin.clear();
            error( "Не удалось прочитать значение, повторите ввод." );
            continue;
        }
        
        if ( value == 'y' || value == 'Y' )
            return true;
        if ( value == 'n' || value == 'N' )
            return false;
        
        error( "Введено некорректное значение, повторите ввод." );
    }
}