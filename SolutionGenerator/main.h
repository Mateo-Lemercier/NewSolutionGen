#ifndef MAIN_H_INCLUDED
#define MAIN_H_INCLUDED

#include "define.h"


int32 Help( int32 argc, char8 *argv[], bool8 binPath );

int32 Clear( int32 argc, char8* argv[], bool8 binPath );
int32 Make( int32 argc, char8* argv[], bool8 binPath );
int32 Open( int32 argc, char8* argv[], bool8 binPath );

int32 Create( int32 argc, char8* argv[], bool8 binPath );
int32 CreateP( int32 argc, char8* argv[], bool8 binPath );
// int32 Duplicate( int32 argc, char8* argv[], bool8 binPath );

int32 Rename( int32 argc, char8* argv[], bool8 binPath );

int32 AddDependency( int32 argc, char8* argv[], bool8 binPath );
int32 RemoveDependency( int32 argc, char8* argv[], bool8 binPath );

int32 AddProperty( int32 argc, char8* argv[], bool8 binPath );
int32 RemoveProperty( int32 argc, char8* argv[], bool8 binPath );
int32 SetStartup( int32 argc, char8* argv[], bool8 binPath );

int32 Delete( int32 argc, char8* argv[], bool8 binPath );

int32 AddPortVcpkg( int32 argc, char8* argv[], bool8 binPath );
int32 RemovePortVcpkg( int32 argc, char8* argv[], bool8 binPath );

int32 main( int32 argc, char8* argv[] );


#endif