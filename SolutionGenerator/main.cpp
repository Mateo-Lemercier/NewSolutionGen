#include <vector>
#include <string>
#include <iostream>
#include <ctime>

#include "main.h"
#include "Settings.h"
#include "SolutionGenerator.h"


int32 Help( int32 argc, char8 *argv[], bool8 const binPath )
{
    if ( binPath ) argv[2] = argv[3];

    if ( argc == 2 )
    {
        std::cout << HELP_MESSAGE;
        return 0;
    }

    if ( argc != 3 ) SG_ERROR( "Too many arguments" )

    std::string const& command = argv[2][0] == '-' ? argv[2]+1 : argv[2];

    if ( command == "help"    || command == "h"  ) { std::cout << HELP_HELP;     return 0; }
    if ( command == "binPath" || command == "bp" ) { std::cout << HELP_BIN_PATH; return 0; }

    if ( command == "clear" || command == "c" ) { std::cout << HELP_CLEAR; return 0; }
    if ( command == "make"  || command == "m" ) { std::cout << HELP_MAKE;  return 0; }
    if ( command == "open"  || command == "o" ) { std::cout << HELP_OPEN;  return 0; }

    if ( command == "create"    || command == "createSolution"   || command == "cs" ) { std::cout << HELP_CREATE;  return 0; }
    if ( command == "createP"   || command == "createProject"    || command == "cp" ) { std::cout << HELP_CREATEP; return 0; }
    // if ( command == "duplicate" || command == "duplicateProject" || command == "dp" ) { std::cout << HELP_DUPLICATE; return 0; }

    if ( command == "rename" || command == "r" ) { std::cout << HELP_RENAME; return 0; }

    if ( command == "addDependency"    || command == "ad" ) { std::cout << HELP_ADD_DEPENDENCY;    return 0; }
    if ( command == "removeDependency" || command == "rd" ) { std::cout << HELP_REMOVE_DEPENDENCY; return 0; }

    if ( command == "addProperty"    || command == "ap" ) { std::cout << HELP_ADD_PROPERTY;    return 0; }
    if ( command == "removeProperty" || command == "rp" ) { std::cout << HELP_REMOVE_PROPERTY; return 0; }
    if ( command == "setStartup"     || command == "ss" ) { std::cout << HELP_SET_STARTUP;     return 0; }

    if ( command == "delete" || command == "d" ) { std::cout << HELP_DELETE; return 0; }

    if ( command == "addPort"    || command == "addVcpkgPort"    || command == "avp" ) { std::cout << HELP_ADD_PORT;    return 0; }
    if ( command == "removePort" || command == "removeVcpkgPort" || command == "rvp" ) { std::cout << HELP_REMOVE_PORT; return 0; }

    SG_ERROR( << command << " is not a valid command" )
}


int32 Clear( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 ) SG_ERROR( "Not enough arguments" )
    if ( argc != 3 ) SG_ERROR( "Too many arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )
    CHECK_ERROR( sg.Clear(), error )

    return 0;
}

int32 Make( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    if ( argc == 3 ) CHECK_ERROR( sg.Make(), error ) // TODO Optimization for one there only one project: Make( std::string const& projectInput )
    else
    {
        std::vector<std::string> projectInputs;
        for ( uint8 i = 3; i < argc; i++ )
            projectInputs.emplace_back( argv[i] );
        CHECK_ERROR( sg.Make( projectInputs ), error )
    }

    return 0;
}

int32 Open( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 ) SG_ERROR( "Not enough arguments" )
    if ( argc != 3 ) SG_ERROR( "Too many arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )
    CHECK_ERROR( sg.Open(), error )

    return 0;
}


int32 Create( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 || argc == 3 ) SG_ERROR( "Not enough arguments" )

    int32 error;

    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2], true ), error )
    CHECK_ERROR( sg.CreateSolution( argv[3], argv[0] ), error )
    CHECK_ERROR( sg.CheckSolutionExists(), error )

    if ( argc == 4 )
    {
        std::string input;
        SG_INPUT( "Do you want a default project to be created ? (o/n)", input )

        if ( input != "o" && input != "O" ) return 0;

        CHECK_ERROR( sg.CreateProject( argv[3], SolutionGenerator::Property{} ), error )

        return 0;
    }

    for ( uint8 i = 4; i < argc; )
    {
        std::vector<std::string> dependencyInputs;
        SolutionGenerator::Property properties {};

        uint8 j = i+1;
        for (; j < argc; j++ )
        {
            bool8 newProject = false;
            switch ( argv[j][0] )
            {
                case '*':
                {
                    dependencyInputs.emplace_back( argv[j]+1 );
                    break;
                }

                case '+':
                {
                    std::string const& propertyInput = argv[j]+1;
                         if ( propertyInput == "pch"    ) properties.Add( SolutionGenerator::Property::PCH );
                    else if ( propertyInput == "vcpkg"  ) properties.Add( SolutionGenerator::Property::VCPKG );
                    else if ( propertyInput == "lib"    ) properties.Add( SolutionGenerator::Property::LIB );
                    else if ( propertyInput == "window" ) properties.Add( SolutionGenerator::Property::WINDOW );
                    else SG_WARNING( << propertyInput << " is not a property" )
                    break;
                }

                default:
                {
                    newProject = true;
                    break;
                }
            }
            if ( newProject ) break;
        }

        CHECK_ERROR( sg.CreateProject( argv[i], properties ), error )
        CHECK_ERROR( sg.AddDependencies( argv[i], dependencyInputs ), error )
        
        i = j;
    }

    return 0;
}

int32 CreateP( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 || argc == 3 ) SG_ERROR( "Not enough arguments" )

    int32 error;

    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    for ( uint8 i = 3; i < argc; )
    {
        std::vector<std::string> dependencyInputs;
        SolutionGenerator::Property properties {};

        uint8 j = i+1;
        for (; j < argc; j++ )
        {
            bool8 newProject = false;
            switch ( argv[j][0] )
            {
                case '*':
                {
                    dependencyInputs.emplace_back( argv[j]+1 );
                    break;
                }

                case '+':
                {
                    std::string const& propertyInput = argv[j]+1;
                         if ( propertyInput == "pch"    ) properties.Add( SolutionGenerator::Property::PCH );
                    else if ( propertyInput == "vcpkg"  ) properties.Add( SolutionGenerator::Property::VCPKG );
                    else if ( propertyInput == "lib"    ) properties.Add( SolutionGenerator::Property::LIB );
                    else if ( propertyInput == "window" ) properties.Add( SolutionGenerator::Property::WINDOW );
                    else SG_WARNING( << propertyInput << " is not a property" )
                    break;
                }

                default:
                {
                    newProject = true;
                    break;
                }
            }
            if ( newProject ) break;
        }

        CHECK_ERROR( sg.CreateProject( argv[i], properties ), error )
        CHECK_ERROR( sg.AddDependencies( argv[i], dependencyInputs ), error )
        
        i = j;
    }

    return 0;
}

// int32 Duplicate( int32 const argc, char8* argv[] )
// {
//     //
//
//     return 0;
// }


int32 Rename( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 || (argc-3)%2 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    for ( uint8 i = 3; i < argc; i+=2 )
        CHECK_ERROR( sg.RenameProject( argv[i], argv[i+1] ), error )

    return 0;
}


int32 AddDependency( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    std::vector<std::string> dependencyInputs;
    for ( uint8 i = 4; i < argc; i++ )
    {
        if ( argv[i][0] != '*' ) { SG_WARNING( "Dependencies starts with \'*\'" ) continue; }
        dependencyInputs.emplace_back( argv[i]+1 );
    }
    CHECK_ERROR( sg.AddDependencies( argv[3], dependencyInputs ), error )

    return 0;
}

int32 RemoveDependency( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    std::vector<std::string> dependencyInputs;
    for ( uint8 i = 4; i < argc; i++ )
    {
        if ( argv[i][0] != '*' ) { SG_WARNING( "Dependencies starts with \'*\'" ) continue; }
        dependencyInputs.emplace_back( argv[i]+1 );
    }
    CHECK_ERROR( sg.RemoveDependencies( argv[3], dependencyInputs ), error )

    return 0;
}


int32 AddProperty( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    SolutionGenerator::Property properties {};
    for ( uint8 i = 4; i < argc; i++ )
    {
        if ( argv[i][0] != '+' ) { SG_WARNING( "Properties starts with \'+\'" ) continue; }
        std::string const& propertyInput = argv[i]+1;
             if ( propertyInput == "pch"    ) properties.Add( SolutionGenerator::Property::PCH );
        else if ( propertyInput == "vcpkg"  ) properties.Add( SolutionGenerator::Property::VCPKG );
        else if ( propertyInput == "lib"    ) properties.Add( SolutionGenerator::Property::LIB );
        else if ( propertyInput == "window" ) properties.Add( SolutionGenerator::Property::WINDOW );
        else SG_WARNING( << propertyInput << " is not a property" )
    }
    CHECK_ERROR( sg.AddProperties( argv[3], properties ), error )

    return 0;
}

int32 RemoveProperty( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    SolutionGenerator::Property properties {};
    for ( uint8 i = 4; i < argc; i++ )
    {
        if ( argv[i][0] != '+' ) { SG_WARNING( "Properties starts with \'+\'" ) continue; }
        std::string const& propertyInput = argv[i]+1;
             if ( propertyInput == "pch"    ) properties.Add( SolutionGenerator::Property::PCH );
        else if ( propertyInput == "vcpkg"  ) properties.Add( SolutionGenerator::Property::VCPKG );
        else if ( propertyInput == "lib"    ) properties.Add( SolutionGenerator::Property::LIB );
        else if ( propertyInput == "window" ) properties.Add( SolutionGenerator::Property::WINDOW );
        else SG_WARNING( << propertyInput << " is not a property" )
    }
    CHECK_ERROR( sg.RemoveProperties( argv[3], properties ), error )

    return 0;
}

int32 SetStartup( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 || argc == 3 ) SG_ERROR( "Not enough arguments" )
    if ( argc != 4 ) SG_ERROR( "Too many arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )
    CHECK_ERROR( sg.SetStartupProject( argv[3] ), error )

    return 0;
}


int32 Delete( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc == 2 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    if ( argc == 3 )
    {
        CHECK_ERROR( sg.DeleteSolution(), error )
        
        return 0;
    }

    for ( uint8 i = 3; i < argc; i++ )
        CHECK_ERROR( sg.DeleteProject( argv[i] ), error )

    return 0;
}


int32 AddPortVcpkg( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    std::vector<std::string> ports;
    for ( uint8 i = 4; i < argc; i++ )
        ports.emplace_back( argv[i] );
    CHECK_ERROR( sg.AddPortsVcpkg( argv[3], ports ), error )

    return 0;
}

int32 RemovePortVcpkg( int32 const argc, char8* argv[], bool8 const binPath )
{
    if ( argc < 5 ) SG_ERROR( "Not enough arguments" )

    int32 error;
    
    SolutionGenerator sg;
    CHECK_ERROR( sg.SetPath( binPath ? ".." : argv[2] ), error )

    std::vector<std::string> ports;
    for ( uint8 i = 4; i < argc; i++ )
        ports.emplace_back( argv[i] );
    CHECK_ERROR( sg.RemovePortsVcpkg( argv[3], ports ), error )

    return 0;
}


int32 main( int32 const argc, char8* argv[] )
{
    srand( time( nullptr ) );
    
    if ( argc == 1 ) SG_ERROR( "Not enough arguments" )
    if ( argv[1][0] != '-' ) SG_ERROR( "Commands starts with \'-\'" )

    std::string const& firstArg = std::string( argv[1]+1 );
    bool8 const binPath = firstArg == "binPath" || firstArg == "bp";
    if ( binPath ) argv[1] = argv[2];

    std::string const& command = argv[1]+1;
    if ( command == "help" || command == "h" ) return Help( argc, argv, binPath );

    if ( command == "clear" || command == "c" ) return Clear( argc, argv, binPath );
    if ( command == "make"  || command == "m" ) return Make( argc, argv, binPath );
    if ( command == "open"  || command == "o" ) return Open( argc, argv, binPath );

    if ( command == "create"    || command == "createSolution"   || command == "cs" ) return Create( argc, argv, binPath );
    if ( command == "createP"   || command == "createProject"    || command == "cp" ) return CreateP( argc, argv, binPath );
    // if ( command == "duplicate" || command == "duplicateProject" || command == "dp" ) return Duplicate( argc, argv, binPath );

    if ( command == "rename" || command == "r" ) return Rename( argc, argv, binPath );

    if ( command == "addDependency"    || command == "ad" ) return AddDependency( argc, argv, binPath );
    if ( command == "removeDependency" || command == "rd" ) return RemoveDependency( argc, argv, binPath );

    if ( command == "addProperty"    || command == "ap" ) return AddProperty( argc, argv, binPath );
    if ( command == "removeProperty" || command == "rp" ) return RemoveProperty( argc, argv, binPath );
    if ( command == "setStartup"     || command == "ss" ) return SetStartup( argc, argv, binPath );

    if ( command == "delete" || command == "d" ) return Delete( argc, argv, binPath );

    if ( command == "addPort"    || command == "addVcpkgPort"    || command == "avp" ) return AddPortVcpkg( argc, argv, binPath );
    if ( command == "removePort" || command == "removeVcpkgPort" || command == "rvp" ) return RemovePortVcpkg( argc, argv, binPath );

    SG_ERROR( << command << " is not a valid command" )
}