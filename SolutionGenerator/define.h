#ifndef DEFINE_H_INCLUDED
#define DEFINE_H_INCLUDED

#include <type_traits> // std::underlying_type
#include <windows.h>
#include <iostream>


// ===== UTILITY MACROS ===== //

#define COUNT_ARGS_IMPL( _1,  _2,  _3,  _4,  _5,  _6,  _7,  _8,  _9, _10,\
                        _11, _12, _13, _14, _15, _16, _17, _18, _19, _20,\
                        _21, _22, _23, _24, _25, _26, _27, _28, _29, _30,\
                        _31, _32, _33, _34, _35, _36, _37, _38, _39, _40,\
                        _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, N, ... ) N
/// @brief Counts how many arguments are sent in the macro
/// @note 1-50 Arguments (0 not supported)
/// @note After doing macro-expansion
#define XCOUNT_ARGS(...) COUNT_ARGS_IMPL( __VA_ARGS__,\
                        50, 49, 48, 47, 46, 45, 44, 43, 42, 41,\
                        40, 39, 38, 37, 36, 35, 34, 33, 32, 31,\
                        30, 29, 28, 27, 26, 25, 24, 23, 22, 21,\
                        20, 19, 18, 17, 16, 15, 14, 13, 12, 11,\
                        10,  9,  8,  7,  6,  5,  4,  3,  2,  1 )

/// @brief Adds semicolons to macro arguments
/// @note Before doing macro-expansion
#define STRINGIFY(s) #s
/// @brief Adds semicolons to macro arguments
/// @note After doing macro-expansion
#define XSTRINGIFY(s) STRINGIFY(s)

/// @brief Concatenates 2 macro arguments
/// @note Before doing macro-expansion
#define CONCAT2(a,b) a##b
/// @brief Concatenates 2 macro arguments
/// @note After doing macro-expansion
#define XCONCAT2(a,b) CONCAT2(a,b)
/// @brief Concatenates 3 macro arguments
/// @note Before doing macro-expansion
#define CONCAT3(a,b,c) a##b##c
/// @brief Concatenates 3 macro arguments
/// @note After doing macro-expansion
#define XCONCAT3(a,b,c) CONCAT3(a,b,c)
/// @brief Concatenates 4 macro arguments
/// @note Before doing macro-expansion
#define CONCAT4(a,b,c,d) a##b##c##d
/// @brief Concatenates 4 macro arguments
/// @note After doing macro-expansion
#define XCONCAT4(a,b,c,d) CONCAT4(a,b,c,d)
/// @brief Concatenates 5 macro arguments
/// @note Before doing macro-expansion
#define CONCAT5(a,b,c,d,e) a##b##c##d##e
/// @brief Concatenates 5 macro arguments
/// @note After doing macro-expansion
#define XCONCAT5(a,b,c,d,e) CONCAT5(a,b,c,d,e)
#define CONCAT_IMPL(a,b) a##b
#define XCONCAT_IMPL(a,b) CONCAT_IMPL(a,b)
/// @brief Concatenates 2-5 macro arguments
/// @note After doing macro-expansion
#define XCONCAT(...) XCONCAT_IMPL( CONCAT, XCOUNT_ARGS( __VA_ARGS__ ) )( __VA_ARGS__ )


// ===== SG MACROS ===== //

#define SG_VERSION "2.0"

#define SG_STYLE( style ) "\033[" style "m"
#define SG_STYLE_RESET      SG_STYLE( "0" )
#define SG_STYLE_ERROR      SG_STYLE( "31" )
#define SG_STYLE_SUCCESS    SG_STYLE( "32" )
#define SG_STYLE_SUBSUCCESS SG_STYLE( "2;32" ) "  "
#define SG_STYLE_WARNING    SG_STYLE( "33" ) "  "
#define SG_STYLE_INPUT      SG_STYLE( "36" )
#define SG_STYLE_OUTPUT     SG_STYLE( "2;36" ) "  "

#define SG_ERROR( message ) { std::cout << SG_STYLE_ERROR message "\n" SG_STYLE_RESET; return 1; }
#define SG_ERROR_ARG( message, returnArg ) { std::cout << SG_STYLE_ERROR message "\n" SG_STYLE_RESET; error = 1; return returnArg; }
#define SG_SUCCESS( message ) std::cout << SG_STYLE_SUCCESS message "\n" SG_STYLE_RESET;
#define SG_SUBSUCCESS( message ) std::cout << SG_STYLE_SUBSUCCESS message "\n" SG_STYLE_RESET;
#define SG_WARNING( message ) std::cout << SG_STYLE_WARNING message "\n" SG_STYLE_RESET;
#define SG_INPUT( message, input ) std::cout << SG_STYLE_INPUT message SG_STYLE_OUTPUT "> "; std::cin >> input; std::cout << SG_STYLE_RESET;
#define SG_OUTPUT( message ) std::cout << SG_STYLE_OUTPUT message "\n" SG_STYLE_RESET;

#define CREATE_FOLDER( path, name, type, success )\
    if ( fs::exists( path ) == false ) {\
        if ( fs::create_directory( path ) == false ) SG_##type( name << "/ could not be created" )\
        else SG_##success##SUCCESS( name << "/ was created" ) }

#define RENAME_FOLDER_FILE( oldPath, newPath, oldName, newName, error, type, success ) {\
    fs::rename( oldPath, newPath, error );\
    if ( error ) SG_##type( oldName << " could not be renamed " << newName )\
    else SG_##success##SUCCESS( oldName << " was renamed " << newName ) }

#define DELETE_FILE( path, name, error, type, success ) {\
    fs::remove( path, error );\
    if ( error ) SG_##type( name << " could not be deleted" )\
    else SG_##success##SUCCESS( name << " was deleted" ) }

#define DELETE_FOLDER( path, name, error, type, success ) {\
    fs::remove_all( path, error );\
    if ( error ) SG_##type( name << "/ could not be deleted" )\
    else SG_##success##SUCCESS( name << "/ was deleted" ) }

#define CHECK_ERROR( function, error ) {\
    error = function;\
    if ( error ) return error; }


// ===== DEFAULT USINGS ===== //

using bool8 = bool;

using char8 = char;
using char16= wchar_t;
using uchar8 = unsigned char;

using int8 = __int8;
using int16 = __int16;
using int32 = __int32;
using int64 = __int64;

using uint8 = unsigned __int8;
using uint16 = unsigned __int16;
using uint32 = unsigned __int32;
using uint64 = unsigned __int64;

using float32 = float;
using float64 = double;

using cstr8 = char8 const*;
using cstr16 = char16 const*;


// ===== MACROS ===== //

#define ENUM_OPERATORS( enum )\
    constexpr enum operator~( enum const a ) { return static_cast<enum>( ~static_cast<std::underlying_type_t<enum>>( a ) ); }\
    constexpr enum operator|( enum const a, enum const b ) { return static_cast<enum>( static_cast<std::underlying_type_t<enum>>( a ) | static_cast<std::underlying_type_t<enum>>( b ) ); }\
    constexpr enum operator&( enum const a, enum const b ) { return static_cast<enum>( static_cast<std::underlying_type_t<enum>>( a ) & static_cast<std::underlying_type_t<enum>>( b ) ); }\
    constexpr enum operator^( enum const a, enum const b ) { return static_cast<enum>( static_cast<std::underlying_type_t<enum>>( a ) ^ static_cast<std::underlying_type_t<enum>>( b ) ); }\
    constexpr enum& operator|=( enum& a, enum const b ) { return a = a | b; }\
    constexpr enum& operator&=( enum& a, enum const b ) { return a = a & b; }\
    constexpr enum& operator^=( enum& a, enum const b ) { return a = a ^ b; }


#endif