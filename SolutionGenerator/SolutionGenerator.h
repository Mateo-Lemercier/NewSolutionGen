#ifndef SOLUTION_GENERATOR_H_INCLUDED
#define SOLUTION_GENERATOR_H_INCLUDED

#include <string>
#include <filesystem>
#include "nlohmann.hpp"
#include "define.h"

namespace fs = std::filesystem;


class SolutionGenerator final
{
public:
    SolutionGenerator() = default;
    ~SolutionGenerator() = default;

    explicit SolutionGenerator( SolutionGenerator const& ) = delete;
    explicit SolutionGenerator( SolutionGenerator&& ) = delete;
    SolutionGenerator& operator=( SolutionGenerator const& ) = delete;
    SolutionGenerator& operator=( SolutionGenerator&& ) = delete;
    
    struct Property;
    struct Project;
    struct Vcxproj;
    struct UserVcxproj;

    // ===== INITIATE ===== //
    
    [[nodiscard]] int32 SetPath( std::string const& path, bool8 create = false );
    [[nodiscard]] int32 CheckSolutionExists();

    // ===== IDE ===== //

    [[nodiscard]] int32 Clear() const;

    [[nodiscard]] int32 Make();
    [[nodiscard]] int32 Make( std::vector<std::string> const& projectsInput );

    [[nodiscard]] int32 Open() const;

    // ===== CREATE ===== //

    [[nodiscard]] int32 CreateSolution( std::string const& solutionName, fs::path const& pathExe ) const;
    [[nodiscard]] int32 CreateProject( std::string const& projectName, Property properties );
    // [[nodiscard]] int32 DuplicateProject( std::string const& project, std::string const& newProjectName );

    // ===== EDIT ===== //

    [[nodiscard]] int32 RenameSolution( std::string const& newSolutionName );
    [[nodiscard]] int32 RenameProject( std::string const& projectInput, std::string const& newProjectName );

    [[nodiscard]] int32 AddDependencies( std::string const& projectInput, std::vector<std::string> const& dependencyInputs );
    [[nodiscard]] int32 RemoveDependencies( std::string const& projectInput, std::vector<std::string> const& dependencyInputs );

    [[nodiscard]] int32 AddProperties( std::string const& projectInput, Property properties );
    [[nodiscard]] int32 RemoveProperties( std::string const& projectInput, Property properties );
    [[nodiscard]] int32 SetStartupProject( std::string const& projectInput );

    [[nodiscard]] int32 AddPortsVcpkg( std::string const& projectInput, std::vector<std::string> const& ports );
    [[nodiscard]] int32 RemovePortsVcpkg( std::string const& projectInput, std::vector<std::string> const& ports );

    // ===== DELETE ===== //

    [[nodiscard]] int32 DeleteSolution();
    [[nodiscard]] int32 DeleteProject( std::string const& projectInput );

private:
    [[nodiscard]] static std::string GenerateGuid();
    [[nodiscard]] static bool8 IsProjectGuid( std::string const& projectInput );
    [[nodiscard]] Project GetProject( std::string const& projectInput, int32& error );

    [[nodiscard]] int32 MakeProjects( std::vector<std::string>& projectsGuid );
    [[nodiscard]] static int32 AddDependenciesToSln( Project const& project, std::string& projectsForSln, std::vector<std::string>& projectsGuid );
    [[nodiscard]] int32 MakeProject( Project const& project );

    [[nodiscard]] int32 AddResToVcxproj( Project const& project, Vcxproj& vcxproj, Vcxproj& vcxprojFilters ) const;
    [[nodiscard]] int32 AddSrcToVcxproj( Project const& project, Vcxproj& vcxproj, Vcxproj& vcxprojFilters  ) const;

    [[nodiscard]] int32 AddDependency( Project& project, std::string const& dependencyInput );
    [[nodiscard]] int32 RemoveDependency( Project& project, std::string const& dependencyInput );

    [[nodiscard]] int32 EnablePropertyPch( Project& project, bool8 window, uint8 printStatus ) const;
    [[nodiscard]] int32 EnablePropertyVcpkg( Project& project, uint8 printStatus );
    [[nodiscard]] int32 EnablePropertyLib( Project& project, uint8 printStatus ) const;
    [[nodiscard]] int32 EnablePropertyWindow( Project& project, uint8 printStatus ) const;

    [[nodiscard]] int32 DisablePropertyPch( Project& project, uint8 printStatus ) const;
    [[nodiscard]] int32 DisablePropertyVcpkg( Project& project, uint8 printStatus );
    [[nodiscard]] int32 DisablePropertyLib( Project& project, uint8 printStatus ) const;
    [[nodiscard]] int32 DisablePropertyWindow( Project& project, uint8 printStatus ) const;

    [[nodiscard]] int32 AddPortVcpkg( Project const& project, nlohmann::json& vcpkgJson, std::string const& port ) const;
    [[nodiscard]] int32 RemovePortVcpkg( Project const& project, nlohmann::json& vcpkgJson, std::string const& port ) const;
    
    // ===== PATHS ===== //

    std::string m_path;
    std::string m_pathBin;
    std::string m_pathConfig;
    std::string m_pathIde;
    std::string m_pathLib;
    std::string m_pathRes;
    std::string m_pathSrc;

    std::string m_pathSettings;
    nlohmann::json m_settingsJson;
};


struct SolutionGenerator::Property
{
    enum Bits: uint8 { PCH_BIT, VCPKG_BIT, LIB_BIT, WINDOW_BIT };
    enum Enum: uint8 { NONE,
        PCH     = 1 << PCH_BIT,
        VCPKG   = 1 << VCPKG_BIT,
        LIB     = 1 << LIB_BIT,
        WINDOW  = 1 << WINDOW_BIT,
    } bitmask = NONE;

    [[nodiscard]] constexpr bool8 HasO( Enum property ) const;
    [[nodiscard]] constexpr bool8 HasA( Enum property ) const;
    [[nodiscard]] constexpr bool8 HasntA( Enum property ) const;

    constexpr void Add( Enum property );
    constexpr void Remove( Enum property );
};

ENUM_OPERATORS( SolutionGenerator::Property::Enum )

constexpr SolutionGenerator::Property operator|( SolutionGenerator::Property const a, SolutionGenerator::Property const b ) { return { a.bitmask | b.bitmask }; }
constexpr SolutionGenerator::Property operator&( SolutionGenerator::Property const a, SolutionGenerator::Property const b ) { return { a.bitmask & b.bitmask }; }
constexpr SolutionGenerator::Property operator^( SolutionGenerator::Property const a, SolutionGenerator::Property const b ) { return { a.bitmask ^ b.bitmask }; }

[[nodiscard]] constexpr bool8 SolutionGenerator::Property::HasO( Enum const property ) const { return bitmask & property; }
[[nodiscard]] constexpr bool8 SolutionGenerator::Property::HasA( Enum const property ) const { return ( bitmask & property ) == property; }
[[nodiscard]] constexpr bool8 SolutionGenerator::Property::HasntA( Enum const property ) const { return ( bitmask & property ) == false; }

constexpr void SolutionGenerator::Property::Add( Enum const property ) { bitmask |= property; }
constexpr void SolutionGenerator::Property::Remove( Enum const property ) { bitmask &= ~property; }


struct SolutionGenerator::Project
{
    std::string name;
    std::string guid;
    nlohmann::json& json;
};

struct SolutionGenerator::Vcxproj
{
    struct { std::string images, shaders, nones; } res;
    struct { std::string clIncludes, clCompiles; } src;
};

struct SolutionGenerator::UserVcxproj
{
    std::string addDep, addIncDir, addLibDir, preproDef;
};


#endif