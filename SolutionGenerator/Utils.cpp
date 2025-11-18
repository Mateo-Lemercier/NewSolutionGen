#include "Utils.h"


namespace Utils {



void NumberToHex( unsigned short const number, std::string& appendTo )
{
    for ( uint32 i = 0; i < 4; i++ )
    {
        unsigned short temp = number;
        temp <<= 4 * i;
        temp >>= 4 * 3;
        char8 character = static_cast<char8>( temp );
        if ( character < 10 ) character += '0';
        else character += 'A' - 10;
        appendTo += character;
    }
}



}
