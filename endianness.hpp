#pragma once

#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <type_traits>

enum class MyEndianness : int
{
    MY_BIG_ENDIAN,
    MY_LITTLE_ENDIAN 
};

inline MyEndianness endianness()
{
    static const MyEndianness retval = []
    {
        const std::uint16_t value = 1;
        const std::uint8_t* ptr = reinterpret_cast<const std::uint8_t*>( &value );
        return ptr[ 0 ] ? MyEndianness::MY_LITTLE_ENDIAN : MyEndianness::MY_BIG_ENDIAN;
    }();
    return retval;
}

template< typename T, typename std::enable_if<std::is_arithmetic<T>::value,bool>::type = true >
inline T toBigEndian( T value )
{
    if ( endianness() == MyEndianness::MY_BIG_ENDIAN )
        return value;

    T retval;
    constexpr std::size_t size = sizeof( T );
    const std::uint8_t* src = reinterpret_cast<const std::uint8_t*>( &value );
    std::uint8_t* dst = reinterpret_cast<std::uint8_t*>( &retval );
    for ( std::size_t i = 0; i < size; ++i )
        dst[ i ] = src[ size - 1 - i ];
    return retval;
}

template< typename T, typename std::enable_if<std::is_arithmetic<T>::value,bool>::type = true >
inline T fromBigEndian( T value )
{
    if ( endianness() == MyEndianness::MY_BIG_ENDIAN )
        return value;

    T retval;
    constexpr std::size_t size = sizeof( T );
    const std::uint8_t* src = reinterpret_cast<const std::uint8_t*>( &value );
    std::uint8_t* dst = reinterpret_cast<std::uint8_t*>( &retval );
    for ( std::size_t i = 0; i < size; ++i )
        dst[ i ] = src[ size - 1 - i ];
    return retval;
}

template< typename T, typename std::enable_if<std::is_arithmetic<T>::value,bool>::type = true >
inline bool writeBigEndian( std::ostream& stream, T value )
{
    value = toBigEndian( value );
    stream.write( reinterpret_cast<const char*>( &value ), sizeof( T ) );
    return stream.good();
}

template< typename T, typename std::enable_if<std::is_arithmetic<T>::value,bool>::type = true >
inline bool readBigEndian( std::istream& stream, T& value )
{
    T buffer{};
    if ( !stream.read( reinterpret_cast<char*>( &buffer ), sizeof( T ) ) )
        return false;
    value = fromBigEndian( buffer );
    return true;
}