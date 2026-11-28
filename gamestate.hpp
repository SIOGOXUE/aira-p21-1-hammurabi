#pragma once

#include <cstdint>
#include <fstream>
#include <array>
#include "endianness.hpp"
#include "resources.hpp"
#include <iostream>

class GameState
{
public:
    using History = std::array<Resources,10>;

public:
    GameState( const char* saveFile )
        : m_history()
        , m_year( 0 )
        , m_saveFile( saveFile )
    {}

    History history() const
        { return m_history; }

    int year() const
        { return m_year + 1; }

    Resources& resources()
        { return m_history[ m_year ]; }

    const Resources& resources() const
        { return m_history[ m_year ]; }

    Resources previousResources() const
    { 
        const auto previousYear = m_year - 1; 
        if ( previousYear < 0 )
            return Resources();
        return m_history[ previousYear ]; 
    }

    void toNextYear()
    { 
        if ( isJustBegan() )
            return;
        m_year += 1;
        m_history[ m_year ] = m_history[ m_year - 1 ];
    }

    bool isJustBegan() const
    { 
        return m_year == 0 && 
               ( resources().food == Resources().food ) && 
               ( resources().people == Resources().people ); 
    }

    bool hasSave() const
    {
        std::ifstream stream;
        stream.open( m_saveFile );
        const bool retval = stream.is_open();
        stream.close();
        return retval;
    }

    int save() const
    {
        std::ofstream stream;
        stream.open( m_saveFile, std::ios_base::trunc | std::ios_base::binary );
        if ( !stream.is_open() )
            return -1;

        writeBigEndian( stream, m_year );
        for ( decltype( m_year ) i = 0; i <= m_year; ++i )
            m_history[ i ].save( &stream );

        stream.close();
        if ( stream.fail() )
            return -2;

        return 0;
    };

    int load()
    {
        std::ifstream stream;
        stream.open( m_saveFile, std::ios_base::binary );
        if ( !stream.is_open() )
        {
            reset();
            return -1;
        }

        decltype( m_year ) year = 0;
        readBigEndian( stream, year );

        History history;
        for ( decltype( year ) i = 0; i < year + 1; ++i )
            history[ i ].load( &stream );

        m_year = year;
        m_history = history;

        return 0;
    };

private:
    void reset()
    {
        m_history = History();
        m_year = 0;
    }

private:
    History m_history;
    std::int8_t m_year;
    const char* m_saveFile;
};
