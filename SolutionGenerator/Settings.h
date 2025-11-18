#ifndef SETTINGS_H_INCLUDED
#define SETTINGS_H_INCLUDED

#include "define.h"



// Normal    - 0
// Bold      - 1
// Dark      - 2
// Underline - 4

// Foreground:
//   Black   - 30
//   Red     - 31
//   Green   - 32
//   Yellow  - 33
//   Blue    - 34
//   Magenta - 35
//   Cyan    - 36
//   White   - 37

// Background:
//   Black   - 40
//   Red     - 41
//   Green   - 42
//   Yellow  - 43
//   Blue    - 44
//   Magenta - 45
//   Cyan    - 46
//   White   - 47

#define HELP_START SG_STYLE("1;2") "\n"\
    "The SolutionGenerator is a tool that can generate Visual Studio solutions."                                   "\n"\
    "How to use : SolutionGenerator.exe -command ..."                                                            "\n\n"

#define HELP_END "\n" \
    "[]  Required Argument"                                                                                        "\n"\
    "<>  Optional Argument"                                                                                        "\n"\
    "{}  Repeatable Argument"                                                                                      "\n"

#define HELP_MESSAGE HELP_START \
    "Available Commands :"                                                                                         "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|                                                                                                             |\n"\
    "|  -help <command>                                                                                            |\n"\
    "|  -binPath                                                                                                   |\n"\
    "|                                                                                                             |\n"\
    "|  -clear [path]                                                                                              |\n"\
    "|  -make [path] {<project>}                                                                                   |\n"\
    "|  -open [path]                                                                                               |\n"\
    "|                                                                                                             |\n"\
    "|  -create [path] [solution_name] {<project_name> {*<dependency>} {+<property>}}                              |\n"\
    "|  -createP [path] {[project_name] {*<dependency>} {+<property>}}                                             |\n"\
    /*"|  -duplicate [path] [project] [new_project_name]                                                             |\n"*/\
    "|                                                                                                             |\n"\
    "|  -rename [path] {[project] [new_project_name]}                                                              |\n"\
    "|                                                                                                             |\n"\
    "|  -addDependency [path] [project] {*[dependency]}                                                            |\n"\
    "|  -removeDependency [path] [project] {*[dependency]}                                                         |\n"\
    "|                                                                                                             |\n"\
    "|  -addProperty [path] [project] {+[property]}                                                                |\n"\
    "|  -removeProperty [path] [project] {+[property]}                                                             |\n"\
    "|  -setStartup [path] [project]                                                                               |\n"\
    "|                                                                                                             |\n"\
    "|  -delete [path] {[project]}                                                                                 |\n"\
    "|                                                                                                             |\n"\
    "|  -addPort [path] [project] {[port]}                                                                         |\n"\
    "|  -removePort [path] [project] {[port]}                                                                      |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_HELP HELP_START \
    "Command: help"                                                                                                "\n"\
    "Description: Prints out the list of available commands."                                                      "\n"\
    "             If <command> is specified: Prints out a detailed explaination of the command."                   "\n"\
    "Alias: h"                                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -help <command>                                                                                            |\n"\
    "|                                                                                                             |\n"\
    "|    command - Name of the command for which you want further informations                                    |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_BIN_PATH HELP_START \
    "Command: binPath"                                                                                             "\n"\
    "Description: Considers that the SolutionGenerator is in the bin folder. Hence removes the need for [path]."   "\n"\
    "Alias: bp"                                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -binPath                                                                                                   |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_CLEAR HELP_START \
    "Command: clear"                                                                                               "\n"\
    "Description: Deletes the ide folder."                                                                         "\n"\
    "Alias: c"                                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -clear [path]                                                                                              |\n"\
    "|                                                                                                             |\n"\
    "|    path - Path to the solution folder                                                                       |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_MAKE HELP_START \
    "Command: make"                                                                                                "\n"\
    "Description: Generates the Visual Studio solution."                                                           "\n"\
    "             If <project> is specified: Only generates the given project and its dependencies."               "\n"\
    "Alias: m"                                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -make [path] {<project>}                                                                                   |\n"\
    "|                                                                                                             |\n"\
    "|    path    - Path to the solution folder                                                                    |\n"\
    "|    project - Project to make (name or guid)                                                                 |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_OPEN HELP_START \
    "Command: open"                                                                                                "\n"\
    "Description: Opens the ide folder."                                                                           "\n"\
    "Alias: o"                                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -open [path]                                                                                               |\n"\
    "|                                                                                                             |\n"\
    "|    path - Path to the solution folder                                                                       |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_CREATE HELP_START \
    "Command: create"                                                                                              "\n"\
    "Description: Creates a new solution."                                                                         "\n"\
    "             If <project_name> is specified, also creates a new project for the said solution."               "\n"\
    "Alias: createSolution, cs"                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -create [path] [solution_name] {<project_name> {*<dependency>} {+<property>}}                              |\n"\
    "|                                                                                                             |\n"\
    "|    path          - Path to the solution folder                                                              |\n"\
    "|    solution_name - Name of the new solution                                                                 |\n"\
    "|    project_name  - Name of the new project                                                                  |\n"\
    "|    dependency    - New project's dependency (name or guid)                                                  |\n"\
    "|    property      - New project's property (+pch +vcpkg +lib +window)                                        |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_CREATEP HELP_START \
    "Command: createP"                                                                                             "\n"\
    "Description: Creates a new project."                                                                          "\n"\
    "Alias: createProject, cp"                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -createP [path] {[project_name] {*<dependency>} {+<property>}}                                             |\n"\
    "|                                                                                                             |\n"\
    "|    path         - Path to the solution folder                                                               |\n"\
    "|    project_name - Name of the new project                                                                   |\n"\
    "|    dependency   - New project's dependency (name or guid)                                                   |\n"\
    "|    property     - New project's property (+pch +vcpkg +lib +window)                                         |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

// #define HELP_DUPLICATE HELP_START \
//     "Command: duplicate"                                                                                           "\n"\
//     "Description: Creates a new project based on the given one."                                                   "\n"\
//     "Alias: duplicateProject, dp"                                                                                  "\n"\
//     "+-------------------------------------------------------------------------------------------------------------+\n"\
//     "|  -duplicate [path] [project] [new_project_name]                                                             |\n"\
//     "|                                                                                                             |\n"\
//     "|    path             - Path to the solution folder                                                           |\n"\
//     "|    project          - Project to duplicate                                                                  |\n"\
//     "|    new_project_name - Name of the new project                                                               |\n"\
//     "|                                                                                                             |\n"\
//     "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_RENAME HELP_START \
    "Command: rename"                                                                                              "\n"\
    "Description: Renames the given project."                                                                      "\n"\
    "Alias: r"                                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -rename [path] {[project] [new_project_name]}                                                              |\n"\
    "|                                                                                                             |\n"\
    "|    path             - Path to the solution folder                                                           |\n"\
    "|    project          - Project to rename (name or guid)                                                      |\n"\
    "|    new_project_name - New project's name                                                                    |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_ADD_DEPENDENCY HELP_START \
    "Command: addDependency"                                                                                       "\n"\
    "Description: Adds the given dependency to the given project."                                                 "\n"\
    "Alias: ad"                                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -addDependency [path] [project] {*[dependency]}                                                            |\n"\
    "|                                                                                                             |\n"\
    "|    path       - Path to the solution folder                                                                 |\n"\
    "|    project    - Project to add the dependency to (name or guid)                                             |\n"\
    "|    dependency - Project to add as a dependency (name or guid)                                               |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_REMOVE_DEPENDENCY HELP_START \
    "Command: removeDependency"                                                                                    "\n"\
    "Description: Removes the given dependency from the given project."                                            "\n"\
    "Alias: rd"                                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -removeDependency [path] [project] {*[dependency]}                                                         |\n"\
    "|                                                                                                             |\n"\
    "|    path       - Path to the solution folder                                                                 |\n"\
    "|    project    - Project to remove the dependency from (name or guid)                                        |\n"\
    "|    dependency - Project to remove as a dependency (name or guid)                                            |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_ADD_PROPERTY HELP_START \
    "Command: addProperty"                                                                                         "\n"\
    "Description: Adds the given property to the given project."                                                   "\n"\
    "Alias: ap"                                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -addProperty [path] [project] {+[property]}                                                                |\n"\
    "|                                                                                                             |\n"\
    "|    path     - Path to the solution folder                                                                   |\n"\
    "|    project  - Project to add the property to (name or guid)                                                 |\n"\
    "|    property - Property to add to the project (+pch +vcpkg +lib +window)                                     |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_REMOVE_PROPERTY HELP_START \
    "Command: removeProperty"                                                                                      "\n"\
    "Description: Removes the given property from the given project."                                              "\n"\
    "Alias: rp"                                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -removeProperty [path] [project] {+[property]}                                                             |\n"\
    "|                                                                                                             |\n"\
    "|    path     - Path to the solution folder                                                                   |\n"\
    "|    project  - Project to remove the property from (name or guid)                                            |\n"\
    "|    property - Property to remove from the project (+pch +vcpkg +lib +window)                                |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_SET_STARTUP HELP_START \
    "Command: setStartup"                                                                                          "\n"\
    "Description: Sets the given project as the default project."                                                  "\n"\
    "Alias: ss"                                                                                                    "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -setStartup [path] [project]                                                                               |\n"\
    "|                                                                                                             |\n"\
    "|    path    - Path to the solution folder                                                                    |\n"\
    "|    project - Project to set as the startup project (name or guid)                                           |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_DELETE HELP_START \
    "Command: delete"                                                                                              "\n"\
    "Description: Deletes the given project."                                                                      "\n"\
    "Alias: d"                                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -delete [path] {[project]}                                                                                 |\n"\
    "|                                                                                                             |\n"\
    "|    path    - Path to the solution folder                                                                    |\n"\
    "|    project - Project to delete (name or guid)                                                               |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_ADD_PORT HELP_START \
    "Command: addPort"                                                                                             "\n"\
    "Description: Adds the given vcpkg port to the given project."                                                 "\n"\
    "Alias: addVcpkgPort, avp"                                                                                     "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -addPort [path] [project] {[port]}                                                                         |\n"\
    "|                                                                                                             |\n"\
    "|    path    - Path to the solution folder                                                                    |\n"\
    "|    project - Project to add the vcpkg port to (name or guid)                                                |\n"\
    "|    port    - Vcpkg port to add to the project                                                               |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET

#define HELP_REMOVE_PORT HELP_START \
    "Command: removePort"                                                                                          "\n"\
    "Description: Remove the given vcpkg port from the given project."                                             "\n"\
    "Alias: removeVcpkgPort, rvp"                                                                                  "\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n"\
    "|  -removePort [path] [project] {[port]}                                                                      |\n"\
    "|                                                                                                             |\n"\
    "|    path    - Path to the solution folder                                                                    |\n"\
    "|    project - Project to remove the vcpkg port from (name or guid)                                           |\n"\
    "|    port    - Vcpkg port to remove from the project                                                          |\n"\
    "|                                                                                                             |\n"\
    "+-------------------------------------------------------------------------------------------------------------+\n" HELP_END SG_STYLE_RESET



#define SETTINGS_JSON( solutionName, solutionGuid ) (\
    "{"                                                    "\n"\
    "    \"projects\": {},"                                "\n"\
    "    \"projects_name_to_guid\": {},"                   "\n"\
    "    \"solution_guid\": \"" + (solutionGuid) + "\","   "\n"\
    "    \"solution_name\": \"" + (solutionName) + "\","   "\n"\
    "    \"startup_project\": \"\","                       "\n"\
    "    \"version\": \"" SG_VERSION "\""                  "\n"\
    "}")

#define PROJECT_JSON( projectName ) \
    "{"                                                    "\n"\
    "    \"config-debug\": {"                              "\n"\
    "        \"additionalDependencies\": [],"              "\n"\
    "        \"additionalIncludeDirectories\": [],"        "\n"\
    "        \"additionalLibraryDirectories\": [],"        "\n"\
    "        \"preprocessorDefinitions\": []"              "\n"\
    "    },"                                               "\n"\
    "    \"config-release\": {"                            "\n"\
    "        \"additionalDependencies\": [],"              "\n"\
    "        \"additionalIncludeDirectories\": [],"        "\n"\
    "        \"additionalLibraryDirectories\": [],"        "\n"\
    "        \"preprocessorDefinitions\": []"              "\n"\
    "    },"                                               "\n"\
    "    \"dependencies\": [],"                            "\n"\
    "    \"dependents\": [],"                              "\n"\
    "    \"name\": \"" + (projectName) + "\","             "\n"\
    "    \"property-pch\": false,"                         "\n"\
    "    \"property-vcpkg\": false,"                       "\n"\
    "    \"property-lib\": false,"                         "\n"\
    "    \"property-window\": false"                       "\n"\
    "}"



#define PCH_H \
    "#ifndef PCH_H"                          "\n"\
    "#define PCH_H"                          "\n"\
    ""                                       "\n"\
    "#include <iostream>"                    "\n"\
    ""                                       "\n"\
    "#endif"

#define PCH_H_WINDOW \
    "#ifndef PCH_H"                          "\n"\
    "#define PCH_H"                          "\n"\
    ""                                       "\n"\
    "#include <windows.h>"                   "\n"\
    ""                                       "\n"\
    "#endif"

#define PCH_CPP \
    "#include \"pch.h\""                     "\n"\
    ""



#define MAIN_H \
    "#ifndef MAIN_H"                         "\n"\
    "#define MAIN_H"                         "\n"\
    ""                                       "\n"\
    ""                                       "\n"\
    ""                                       "\n"\
    "#endif"

#define MAIN_CPP \
    "#include <iostream>"                    "\n"\
    "#include \"main.h\""                    "\n"\
    ""                                       "\n"\
    "int main()"                             "\n"\
    "{"                                      "\n"\
    "    std::cout << \"Hello, World!\\n\";" "\n"\
    "    return 0;"                          "\n"\
    "}"

#define MAIN_CPP_PCH \
    "#include \"pch.h\""                     "\n"\
    "#include \"main.h\""                    "\n"\
    ""                                       "\n"\
    "int main()"                             "\n"\
    "{"                                      "\n"\
    "    std::cout << \"Hello, World!\\n\";" "\n"\
    "    return 0;"                          "\n"\
    "}"

#define MAIN_CPP_WINDOW \
    "#include <windows.h>"                                                                 "\n"\
    "#include \"main.h\""                                                                  "\n"\
    ""                                                                                     "\n"\
    "int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)" "\n"\
    "{"                                                                                    "\n"\
    "    return 0;"                                                                        "\n"\
    "}"

#define MAIN_CPP_PCH_WINDOW \
    "#include \"pch.h\""                                                                   "\n"\
    "#include \"main.h\""                                                                  "\n"\
    ""                                                                                     "\n"\
    "int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR cmdLine, int cmdShow)" "\n"\
    "{"                                                                                    "\n"\
    "    return 0;"                                                                        "\n"\
    "}"



#define VCPKG_CONFIGURATION \
    "{"                                                                                                    "\n"\
    "    \"default-registry\": {"                                                                          "\n"\
    "        \"baseline\": \"5a3e638f449206ac10f82f2171a21333004d7306\","                                  "\n"\
    "        \"kind\": \"git\","                                                                           "\n"\
    "        \"repository\": \"https://github.com/microsoft/vcpkg\""                                       "\n"\
    "    },"                                                                                               "\n"\
    "    \"registries\": ["                                                                                "\n"\
    "        {"                                                                                            "\n"\
    "            \"kind\": \"artifact\","                                                                      "\n"\
    "            \"location\": \"https://github.com/microsoft/vcpkg-ce-catalog/archive/refs/heads/main.zip\"," "\n"\
    "            \"name\": \"microsoft\""                                                                      "\n"\
    "        }"                                                                                            "\n"\
    "    ]"                                                                                                "\n"\
    "}"

#define VCPKG_JSON \
    "{"                                      "\n"\
    "    \"dependencies\": []"               "\n"\
    "}"



#define PROJECT_GLOBAL_SECTION( projectGuid ) (\
    "\t""\t""{" + (projectGuid) + "}.Debug|x64.ActiveCfg = Debug|x64"                                                                                                                                                       "\n"\
    "\t""\t""{" + (projectGuid) + "}.Debug|x64.Build.0 = Debug|x64"                                                                                                                                                         "\n"\
    "\t""\t""{" + (projectGuid) + "}.Debug|x86.ActiveCfg = Debug|Win32"                                                                                                                                                     "\n"\
    "\t""\t""{" + (projectGuid) + "}.Debug|x86.Build.0 = Debug|Win32"                                                                                                                                                       "\n"\
    "\t""\t""{" + (projectGuid) + "}.Release|x64.ActiveCfg = Release|x64"                                                                                                                                                   "\n"\
    "\t""\t""{" + (projectGuid) + "}.Release|x64.Build.0 = Release|x64"                                                                                                                                                     "\n"\
    "\t""\t""{" + (projectGuid) + "}.Release|x86.ActiveCfg = Release|Win32"                                                                                                                                                 "\n"\
    "\t""\t""{" + (projectGuid) + "}.Release|x86.Build.0 = Release|Win32"                                                                                                                                                   "\n")

#define SLN( projects, globalSection, solutionGuid ) (\
    "Microsoft Visual Studio Solution File, Format Version 12.00"                                                                                                                                                           "\n"\
    "# Visual Studio Version 17"                                                                                                                                                                                            "\n"\
    "VisualStudioVersion = 17.9.34622.214"                                                                                                                                                                                  "\n"\
    "MinimumVisualStudioVersion = 10.0.40219.1"                                                                                                                                                                             "\n"\
    + (projects) +                                                                                                                                                                                                              \
    "Global"                                                                                                                                                                                                                "\n"\
    "\t""GlobalSection(SolutionConfigurationPlatforms) = preSolution"                                                                                                                                                       "\n"\
    "\t""\t""Debug|x64 = Debug|x64"                                                                                                                                                                                         "\n"\
    "\t""\t""Debug|x86 = Debug|x86"                                                                                                                                                                                         "\n"\
    "\t""\t""Release|x64 = Release|x64"                                                                                                                                                                                     "\n"\
    "\t""\t""Release|x86 = Release|x86"                                                                                                                                                                                     "\n"\
    "\t""EndGlobalSection"                                                                                                                                                                                                  "\n"\
    "\t""GlobalSection(ProjectConfigurationPlatforms) = postSolution"                                                                                                                                                       "\n"\
    + (globalSection) +                                                                                                                                                                                                         \
    "\t""EndGlobalSection"                                                                                                                                                                                                  "\n"\
    "\t""GlobalSection(SolutionProperties) = preSolution"                                                                                                                                                                   "\n"\
    "\t""\t""HideSolutionNode = FALSE"                                                                                                                                                                                      "\n"\
    "\t""EndGlobalSection"                                                                                                                                                                                                  "\n"\
    "\t""GlobalSection(ExtensibilityGlobals) = postSolution"                                                                                                                                                                "\n"\
    "\t""\t""SolutionGuid = {" + (solutionGuid) + "}"                                                                                                                                                                       "\n"\
    "\t""EndGlobalSection"                                                                                                                                                                                                  "\n"\
    "EndGlobal"                                                                                                                                                                                                             "\n")



#define VCXPROJ( project, usePch, useVcpkg, isLib, isWindow, configDebug, configRelease, projectReferences, vcxproj ) (\
    "<?xml version=\"1.0\" encoding=\"utf-8\"?>"                                                                                                                                                                            "\n"\
    "<Project DefaultTargets=\"Build\" xmlns=\"http://schemas.microsoft.com/developer/msbuild/2003\">"                                                                                                                      "\n"\
    "    <ItemGroup Label=\"ProjectConfigurations\">"                                                                                                                                                                       "\n"\
    "        <ProjectConfiguration Include=\"Debug|Win32\">"                                                                                                                                                                "\n"\
    "            <Configuration>Debug</Configuration>"                                                                                                                                                                      "\n"\
    "            <Platform>Win32</Platform>"                                                                                                                                                                                "\n"\
    "        </ProjectConfiguration>"                                                                                                                                                                                       "\n"\
    "        <ProjectConfiguration Include=\"Release|Win32\">"                                                                                                                                                              "\n"\
    "            <Configuration>Release</Configuration>"                                                                                                                                                                    "\n"\
    "            <Platform>Win32</Platform>"                                                                                                                                                                                "\n"\
    "        </ProjectConfiguration>"                                                                                                                                                                                       "\n"\
    "        <ProjectConfiguration Include=\"Debug|x64\">"                                                                                                                                                                  "\n"\
    "            <Configuration>Debug</Configuration>"                                                                                                                                                                      "\n"\
    "            <Platform>x64</Platform>"                                                                                                                                                                                  "\n"\
    "        </ProjectConfiguration>"                                                                                                                                                                                       "\n"\
    "        <ProjectConfiguration Include=\"Release|x64\">"                                                                                                                                                                "\n"\
    "            <Configuration>Release</Configuration>"                                                                                                                                                                    "\n"\
    "            <Platform>x64</Platform>"                                                                                                                                                                                  "\n"\
    "        </ProjectConfiguration>"                                                                                                                                                                                       "\n"\
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <PropertyGroup Label=\"Globals\">"                                                                                                                                                                                 "\n"\
    "        <ProjectGuid>{" + (project).guid + "}</ProjectGuid>"                                                                                                                                                           "\n"\
    "        <RootNamespace>MonProjet1</RootNamespace>"                                                                                                                                                                     "\n"\
    "        <Keyword>Win32Proj</Keyword>"                                                                                                                                                                                  "\n"\
    /*"        <VCProjectVersion>???</VCProjectVersion>"                                                                                                                                                                   "\n"*/\
    /*"        <WindowsTargetPlatformVersion>???</WindowsTargetPlatformVersion>"                                                                                                                                           "\n"*/\
    "    </PropertyGroup>"                                                                                                                                                                                                  "\n"\
    "    <Import Project=\"$(VCTargetsPath)\\Microsoft.Cpp.Default.props\" />"                                                                                                                                              "\n"\
    "    <PropertyGroup Label=\"Configuration\">"                                                                                                                                                                           "\n"\
    "        <ConfigurationType>" + (isLib) + "</ConfigurationType>"                                                                                                                                                        "\n"\
    "        <UseDebugLibraries Condition=\"'$(Configuration)'=='Debug'\">true</UseDebugLibraries>"                                                                                                                         "\n"\
    "        <UseDebugLibraries Condition=\"'$(Configuration)'=='Release'\">false</UseDebugLibraries>"                                                                                                                      "\n"\
    "        <PlatformToolset>v143</PlatformToolset>"                                                                                                                                                                       "\n"\
    "        <WholeProgramOptimization Condition=\"'$(Configuration)'=='Release'\">true</WholeProgramOptimization>"                                                                                                         "\n"\
    "        <CharacterSet>Unicode</CharacterSet>"                                                                                                                                                                          "\n"\
    "    </PropertyGroup>"                                                                                                                                                                                                  "\n"\
    "    <Import Project=\"$(VCTargetsPath)\\Microsoft.Cpp.props\" />"                                                                                                                                                      "\n"\
    "    <ImportGroup Label=\"ExtensionSettings\" />"                                                                                                                                                                       "\n"\
    "    <ImportGroup Label=\"PropertySheets\">"                                                                                                                                                                            "\n"\
    "        <Import Project=\"$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props\" Condition=\"exists('$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props')\" Label=\"LocalAppDataPlatform\" />"                       "\n"\
    "    </ImportGroup>"                                                                                                                                                                                                    "\n"\
    "    <PropertyGroup Label=\"UserMacros\" />"                                                                                                                                                                            "\n"\
    "    <PropertyGroup>"                                                                                                                                                                                                   "\n"\
    "        <OutDir>$(ProjectDir)$(Platform)\\$(Configuration)\\</OutDir>"                                                                                                                                                 "\n"\
    "        <IntDir>$(ProjectDir)$(Platform)\\$(Configuration)\\intermediate\\</IntDir>"                                                                                                                                   "\n"\
    "    </PropertyGroup>"                                                                                                                                                                                                  "\n"\
    "    <PropertyGroup Label=\"Vcpkg\">"                                                                                                                                                                                   "\n"\
    "        <VcpkgEnabled>" + (useVcpkg) + "</VcpkgEnabled>"                                                                                                                                                               "\n"\
    "        <VcpkgEnableManifest>" + (useVcpkg) + "</VcpkgEnableManifest>"                                                                                                                                                 "\n"\
    "        <VcpkgManifestRoot>$(SolutionDir)..\\config\\" + (project).name + "</VcpkgManifestRoot>"                                                                                                                       "\n"\
    "        <VcpkgInstalledDir>$(SolutionDir)\\vcpkg_installed\\$(VcpkgTriplet)</VcpkgInstalledDir>"                                                                                                                       "\n"\
    "    </PropertyGroup>"                                                                                                                                                                                                  "\n"\
    "    <ItemDefinitionGroup>"                                                                                                                                                                                             "\n"\
    "        <ClCompile>"                                                                                                                                                                                                   "\n"\
    "            <WarningLevel>Level3</WarningLevel>"                                                                                                                                                                       "\n"\
    "            <FunctionLevelLinking Condition=\"'$(Configuration)'=='Release'\">true</FunctionLevelLinking>"                                                                                                             "\n"\
    "            <IntrinsicFunctions Condition=\"'$(Configuration)'=='Release'\">true</IntrinsicFunctions>"                                                                                                                 "\n"\
    "            <SDLCheck>true</SDLCheck>"                                                                                                                                                                                 "\n"\
    "            <PreprocessorDefinitions Condition=\"'$(Configuration)|$(Platform)'=='Debug|Win32'\">WIN32;_DEBUG;" + (configDebug).preproDef + "%(PreprocessorDefinitions)</PreprocessorDefinitions>"                     "\n"\
    "            <PreprocessorDefinitions Condition=\"'$(Configuration)|$(Platform)'=='Release|Win32'\">WIN32;NDEBUG;" + (configRelease).preproDef + "%(PreprocessorDefinitions)</PreprocessorDefinitions>"                 "\n"\
    "            <PreprocessorDefinitions Condition=\"'$(Configuration)|$(Platform)'=='Debug|x64'\">_DEBUG;" + (configDebug).preproDef + "%(PreprocessorDefinitions)</PreprocessorDefinitions>"                             "\n"\
    "            <PreprocessorDefinitions Condition=\"'$(Configuration)|$(Platform)'=='Release|x64'\">NDEBUG;" + (configRelease).preproDef + "%(PreprocessorDefinitions)</PreprocessorDefinitions>"                         "\n"\
    "            <ConformanceMode>true</ConformanceMode>"                                                                                                                                                                   "\n"\
    "            <LanguageStandard>stdcpp20</LanguageStandard>"                                                                                                                                                             "\n"\
    "            <PrecompiledHeader>" + (usePch) + "</PrecompiledHeader>"                                                                                                                                                   "\n"\
    "            <PrecompiledHeaderFile>pch.h</PrecompiledHeaderFile>"                                                                                                                                                      "\n"\
    "            <AdditionalIncludeDirectories Condition=\"'$(Configuration)'=='Debug'\">$(SolutionDir)..\\src;$(SolutionDir)..\\src\\" + (project).name + ";" + (configDebug).addIncDir + "%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories>"     "\n"\
    "            <AdditionalIncludeDirectories Condition=\"'$(Configuration)'=='Release'\">$(SolutionDir)..\\src;$(SolutionDir)..\\src\\" + (project).name + ";" + (configRelease).addIncDir + "%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories>" "\n"\
    "        </ClCompile>"                                                                                                                                                                                                  "\n"\
    "        <Link>"                                                                                                                                                                                                        "\n"\
    "            <SubSystem>" + (isWindow) + "</SubSystem>"                                                                                                                                                                 "\n"\
    "            <EnableCOMDATFolding Condition=\"'$(Configuration)'=='Release'\">true</EnableCOMDATFolding>"                                                                                                               "\n"\
    "            <OptimizeReferences Condition=\"'$(Configuration)'=='Release'\">true</OptimizeReferences>"                                                                                                                 "\n"\
    "            <GenerateDebugInformation>true</GenerateDebugInformation>"                                                                                                                                                 "\n"\
    "            <AdditionalLibraryDirectories Condition=\"'$(Configuration)'=='Debug'\">" + (configDebug).addLibDir + "%(AdditionalLibraryDirectories)</AdditionalLibraryDirectories>"                                     "\n"\
    "            <AdditionalLibraryDirectories Condition=\"'$(Configuration)'=='Release'\">" + (configRelease).addLibDir + "%(AdditionalLibraryDirectories)</AdditionalLibraryDirectories>"                                 "\n"\
    "            <AdditionalDependencies Condition=\"'$(Configuration)'=='Debug'\">" + (configDebug).addDep + "%(AdditionalDependencies)</AdditionalDependencies>"                                                          "\n"\
    "            <AdditionalDependencies Condition=\"'$(Configuration)'=='Release'\">" + (configRelease).addDep + "%(AdditionalDependencies)</AdditionalDependencies>"                                                      "\n"\
    "        </Link>"                                                                                                                                                                                                       "\n"\
    "        <FxCompile>"                                                                                                                                                                                                   "\n"\
    "            <ObjectFileOutput>$(SolutionDir)../res/Shaders/%(Filename).cso</ObjectFileOutput>"                                                                                                                         "\n"\
    "            <ShaderModel>6.0</ShaderModel>"                                                                                                                                                                            "\n"\
    "        </FxCompile>"                                                                                                                                                                                                  "\n"\
    "    </ItemDefinitionGroup>"                                                                                                                                                                                            "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxproj).src.clIncludes +                                                                                                                                                                                                \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxproj).src.clCompiles +                                                                                                                                                                                                \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxproj).res.images +                                                                                                                                                                                                    \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxproj).res.shaders +                                                                                                                                                                                                   \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxproj).res.nones +                                                                                                                                                                                                     \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (projectReferences) +                                                                                                                                                                                                     \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <Import Project=\"$(VCTargetsPath)\\Microsoft.Cpp.targets\" />"                                                                                                                                                    "\n"\
    "    <ImportGroup Label=\"ExtensionTargets\" />"                                                                                                                                                                        "\n"\
    "</Project>")

#define CLCOMPILE_PCH_CPP( subFolder, fileName ) (\
    "        <ClCompile Include=\"$(SolutionDir)..\\src\\" + (subFolder) + "\\" + (fileName) + "\">"                                                                                                                        "\n"\
    "            <PrecompiledHeader>Create</PrecompiledHeader>"                                                                                                                                                             "\n"\
    "        </ClCompile>"                                                                                                                                                                                                  "\n")

#define VCXPROJ_FILTERS( vcxprojFilters ) (\
    "<?xml version=\"1.0\" encoding=\"utf-8\"?>"                                                                                                                                                                            "\n"\
    "<Project ToolsVersion=\"4.0\" xmlns=\"http://schemas.microsoft.com/developer/msbuild/2003\">"                                                                                                                          "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    "        <Filter Include=\"Header Files\">"                                                                                                                                                                             "\n"\
    "            <UniqueIdentifier>{93995380-89BD-4B04-88EB-625FBE52EBFB}</UniqueIdentifier>"                                                                                                                               "\n"\
    "            <Extensions>h;hh;hpp;hxx;h++;tpp;inl;ipp;inc;xsd</Extensions>"                                                                                                                                             "\n"\
    "        </Filter>"                                                                                                                                                                                                     "\n"\
    "        <Filter Include=\"Source Files\">"                                                                                                                                                                             "\n"\
    "            <UniqueIdentifier>{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</UniqueIdentifier>"                                                                                                                               "\n"\
    "            <Extensions>c;cc;cp;cpp;cxx;c++;ccm;cppm;cxxm;c++m;ixx;def;idl;odl;asm</Extensions>"                                                                                                                       "\n"\
    "        </Filter>"                                                                                                                                                                                                     "\n"\
    "        <Filter Include=\"Images\">"                                                                                                                                                                                   "\n"\
    "            <UniqueIdentifier>{6E901252-3135-5382-5769-143D295A57A6}</UniqueIdentifier>"                                                                                                                               "\n"\
    "            <Extensions>jpg;jpeg;png;dds;bmp;tif;tiff;gif;ico;svg</Extensions>"                                                                                                                                        "\n"\
    "        </Filter>"                                                                                                                                                                                                     "\n"\
    "        <Filter Include=\"Shaders\">"                                                                                                                                                                                  "\n"\
    "            <UniqueIdentifier>{63DC7891-1761-5457-00B4-038C0E2B740B}</UniqueIdentifier>"                                                                                                                               "\n"\
    "            <Extensions>hlsl;glsl;shader;gdshader;vs;vert;ps;frag</Extensions>"                                                                                                                                        "\n"\
    "        </Filter>"                                                                                                                                                                                                     "\n"\
    "        <Filter Include=\"Resource Files\">"                                                                                                                                                                           "\n"\
    "            <UniqueIdentifier>{67DA6AB6-F800-4C08-8B7A-83BB121AAD01}</UniqueIdentifier>"                                                                                                                               "\n"\
    "            <Extensions>rc;cur;dlg;rc2;rct;bin;rgs;resx;wav;mfcribbon-ms</Extensions>"                                                                                                                                 "\n"\
    "        </Filter>"                                                                                                                                                                                                     "\n"\
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxprojFilters).src.clIncludes +                                                                                                                                                                                         \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxprojFilters).src.clCompiles +                                                                                                                                                                                         \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxprojFilters).res.images +                                                                                                                                                                                             \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxprojFilters).res.shaders +                                                                                                                                                                                            \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "    <ItemGroup>"                                                                                                                                                                                                       "\n"\
    + (vcxprojFilters).res.nones +                                                                                                                                                                                              \
    "    </ItemGroup>"                                                                                                                                                                                                      "\n"\
    "</Project>")


#endif