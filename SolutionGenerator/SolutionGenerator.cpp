#include <fstream>
#include <iostream>
#include <windows.h>

#include "Utils.h"
#include "Settings.h"
#include "SolutionGenerator.h"

// TODO Handle Error in EDIT_FILE
#define EDIT_FILE( path, content )\
    {\
        std::ofstream file( path );\
        file << content;\
        file.close();\
    }

#define CREATE_FILE( path, name, content ) EDIT_FILE( path, content ) SG_SUBSUCCESS( << name << " was created" )


char8 ToLowercase( char8 const c ) { return static_cast<char8>( std::tolower( c ) ); }


int32 SolutionGenerator::SetPath( std::string const& path, bool8 const create )
{
    m_path       = path;
    m_pathBin    = path + "/bin";
    m_pathConfig = path + "/config";
    m_pathIde    = path + "/ide";
    m_pathLib    = path + "/lib";
    m_pathRes    = path + "/res";
    m_pathSrc    = path + "/src";

    m_pathSettings = m_pathConfig + "/settings.json";

    if ( create == false )
    {
        int32 error;
        CHECK_ERROR( CheckSolutionExists(), error )
    }

    return 0;
}

int32 SolutionGenerator::CheckSolutionExists()
{
    if ( fs::exists( m_pathSettings ) == false )
        SG_ERROR( "\'" << m_path << "\' doesn't contain a solution" )

    std::ifstream file( m_pathSettings );
    m_settingsJson = nlohmann::json::parse( file );
    file.close();

    return 0;
}

// ===== MAKE ===== //

int32 SolutionGenerator::Clear() const
{
    // Delete ide
    
    std::error_code error;
    DELETE_FOLDER( m_pathIde, "ide", error, ERROR )

    return 0;
}

int32 SolutionGenerator::Make()
{
    // Regroup Projects in list
    
    std::vector<std::string> projectsGuid;

    for ( auto const& projectElement : m_settingsJson["projects"].items() )
        if ( m_settingsJson["startup_project"] == projectElement.key() )
            projectsGuid.insert( projectsGuid.begin(), projectElement.key() );
        else projectsGuid.push_back( projectElement.key() );

    // Make Projects

    int32 error = MakeProjects( projectsGuid );
    if ( error ) return error;
    
    return 0;
}

int32 SolutionGenerator::Make( std::vector<std::string> const& projectsInput )
{
    // Regroup Projects in list
    
    std::vector<std::string> projectsGuid;

    for ( std::string const& projectInput : projectsInput )
    {
        std::string projectGuid;
        if ( IsProjectGuid( projectInput ) ) projectGuid = projectInput;
        else projectGuid = m_settingsJson["projects_name_to_guid"][projectInput];

        bool8 already = false;
        for ( std::string const& projectGuid2 : projectsGuid )
        {
            if ( projectGuid != projectGuid2 ) continue;
            already = true;
            SG_WARNING( "Project \'" << m_settingsJson["projects"][projectGuid]["name"] << "\' written multiple times" )
            break;
        }
        if ( already ) continue;

        projectsGuid.push_back( projectGuid );
    }

    // Make Projects

    int32 error = MakeProjects( projectsGuid );
    if ( error ) return error;
    
    return 0;
}

int32 SolutionGenerator::MakeProjects( std::vector<std::string>& projectsGuid )
{
    // Create ide
    
    CREATE_FOLDER( m_pathIde, "ide", ERROR, SUB )

    // Make Each Project
    
    std::string projectsForSln;
    std::string globalSection;

    for ( std::string const& projectGuid : projectsGuid )
    {
        Project project { m_settingsJson["projects"][projectGuid]["name"], projectGuid, m_settingsJson["projects"][projectGuid] };
        
        int32 error = MakeProject( project );
        if ( error ) return error;
    
        projectsForSln += "Project(\"{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}\") = \"" + project.name + "\", \"" + project.name + "\\" + project.name + ".vcxproj\", \"{" + project.guid + "}\""            "\n";
        CHECK_ERROR( AddDependenciesToSln( project, projectsForSln, projectsGuid ), error )
        projectsForSln += "EndProject"                                                                                                                                                                    "\n";
    
        globalSection += PROJECT_GLOBAL_SECTION( project.guid );
    }

    // Create ide/solution.sln

    std::string const& solutionName = m_settingsJson["solution_name"];
    std::string const& solutionGuid = m_settingsJson["solution_guid"];

    CREATE_FILE( m_pathIde + "/" + solutionName + ".sln", "ide/" + solutionName + ".sln",
        SLN( projectsForSln, globalSection, solutionGuid )
    )

    // Success
    
    SG_SUCCESS( "Solution \'" + solutionName + "\' generated (-make)" )

    return 0;
}

int32 SolutionGenerator::AddDependenciesToSln( Project const& project, std::string& projectsForSln, std::vector<std::string>& projectsGuid )
{
    std::vector<std::string> const& dependenciesJson = project.json["dependencies"];

    if ( dependenciesJson.empty() ) return 0;
    
    projectsForSln += "\t""ProjectSection(ProjectDependencies) = postProject"                                                                                                                             "\n";
    for ( std::string const& dependencyGuid: dependenciesJson )
    {
        projectsForSln += "\t""\t""{" + dependencyGuid + "} = {" + dependencyGuid + "}"                                                                                                                   "\n";

        bool8 already = false;
        for ( std::string const& projectGuid : projectsGuid )
        {
            if ( projectGuid != dependencyGuid ) continue;
            already = true;
            break;
        }
        if ( already ) continue;

        projectsGuid.push_back( dependencyGuid );
    }
    projectsForSln += "\t""EndProjectSection"                                                                                                                                                             "\n";

    return 0;
}

int32 SolutionGenerator::MakeProject( Project const& project )
{
    std::string const pathProjectIde = m_pathIde + "/" + project.name;

    CREATE_FOLDER( pathProjectIde, "ide/" + project.name, ERROR, SUB )

    bool8 const pch    = project.json["property-pch"];
    bool8 const vcpkg  = project.json["property-vcpkg"];
    bool8 const lib    = project.json["property-lib"];
    bool8 const window = project.json["property-window"];

    UserVcxproj configDebug { "", "", "", lib ? "_LIB;" : window ? "_WINDOWS;" : "_CONSOLE;" };
    UserVcxproj configRelease { "", "", "", lib ? "_LIB;" : window ? "_WINDOWS;" : "_CONSOLE;" };

    // Add User Vcxproj to Config Debug

    for ( nlohmann::json const& addDep : project.json["config-debug"]["additionalDependencies"] )
        configDebug.addDep += std::string( addDep ) + ";";

    for ( nlohmann::json const& addIncDir : project.json["config-debug"]["additionalIncludeDirectories"] )
        configDebug.addIncDir += std::string( addIncDir ) + ";";

    for ( nlohmann::json const& addLibDir : project.json["config-debug"]["additionalLibraryDirectories"] )
        configDebug.addLibDir += std::string( addLibDir ) + ";";

    for ( nlohmann::json const& preproDef : project.json["config-debug"]["preprocessorDefinitions"] )
        configDebug.preproDef += std::string( preproDef ) + ";";

    // Add User Vcxproj to Config Release

    for ( nlohmann::json const& addDep : project.json["config-release"]["additionalDependencies"] )
        configRelease.addDep += std::string( addDep ) + ";";

    for ( nlohmann::json const& addIncDir : project.json["config-release"]["additionalIncludeDirectories"] )
        configRelease.addIncDir += std::string( addIncDir ) + ";";

    for ( nlohmann::json const& addLibDir : project.json["config-release"]["additionalLibraryDirectories"] )
        configRelease.addLibDir += std::string( addLibDir ) + ";";

    for ( nlohmann::json const& preproDef : project.json["config-release"]["preprocessorDefinitions"] )
        configRelease.preproDef += std::string( preproDef ) + ";";

    // Add Dependencies to Both User Vcxproj
    
    std::string projectReferences;

    std::vector<std::string> const& dependenciesGuid = project.json["dependencies"];
    for ( std::string const& dependencyGuid : dependenciesGuid )
    {
        std::string const& dependencyName = m_settingsJson["projects"][dependencyGuid]["name"];

        configDebug.addIncDir += "$(SolutionDir)..\\src\\" + dependencyName + ";";
        configDebug.addLibDir += "$(SolutionDir)" + dependencyName + "\\$(Platform)\\$(Configuration);";
        configDebug.addDep += dependencyName + ".lib;";

        configRelease.addIncDir += "$(SolutionDir)..\\src\\" + dependencyName + ";";
        configRelease.addLibDir += "$(SolutionDir)" + dependencyName + "\\$(Platform)\\$(Configuration);";
        configRelease.addDep += dependencyName + ".lib;";

        projectReferences +=
            "        <ProjectReference Include=\"$(SolutionDir)\\" + dependencyName + "\\" + dependencyName + ".vcxproj\">"                                                                               "\n"
            "            <Project>{" + dependencyGuid + "}</Project>"                                                                                                                                     "\n"
            "        </ProjectReference>"                                                                                                                                                                 "\n";
    }

    int32 error;
    Vcxproj vcxproj, vcxprojFilters;
    CHECK_ERROR( AddResToVcxproj( project, vcxproj, vcxprojFilters ), error )
    CHECK_ERROR( AddSrcToVcxproj( project, vcxproj, vcxprojFilters ), error )

    std::string const vcxprojPath = pathProjectIde + "/" + project.name + ".vcxproj";
    
    std::ofstream vcxprojFileWrite( vcxprojPath );
    vcxprojFileWrite << VCXPROJ(
        project,
        pch    ? "Use"           : "NotUsing",
        vcpkg  ? "true"          : "false",
        lib    ? "StaticLibrary" : "Application",
        window ? "Windows"       : "Console",
        configDebug,
        configRelease,
        projectReferences,
        vcxproj );
    vcxprojFileWrite.close();
    
    SG_SUBSUCCESS( "ide/" << project.name << "/" << project.name << ".vcxproj was created" )

    std::ofstream vcxprojFiltersFileWrite( vcxprojPath + ".filters" );
    vcxprojFiltersFileWrite << VCXPROJ_FILTERS( vcxprojFilters );
    vcxprojFiltersFileWrite.close();
    
    SG_SUBSUCCESS( "ide/" << project.name << "/" << project.name << ".vcxproj.filters was created" )
    
    SG_SUCCESS( "Project \'" << project.name << "\' generated (-make)" )

    return 0;
}

int32 SolutionGenerator::AddResToVcxproj( Project const& project, Vcxproj& vcxproj, Vcxproj& vcxprojFilters ) const
{
    std::string const pathProjectRes = m_pathRes + "/" + project.name;
    
    if ( fs::exists( m_pathRes ) == false ) return 0;
    if ( fs::exists( pathProjectRes ) == false ) return 0;

    std::vector<std::string> directories { pathProjectRes };
    std::vector<std::string> directoriesFromRes { project.name };

    for ( uint32 i = 0; i < directories.size(); i++ )
    {
        for ( fs::directory_entry const& entry : fs::directory_iterator( directories[i] ) )
        {
            if ( entry.is_directory() )
            {
                directories.push_back( directories[i] + "/" + entry.path().filename().string() );
                directoriesFromRes.push_back( directoriesFromRes[i] + "\\" + entry.path().filename().string() );
                continue;
            }

            std::string const& filename = entry.path().filename().string();
            std::string const& extension = entry.path().extension().string();

            if ( extension == ".jpg"  ||
                 extension == ".jpeg" ||
                 extension == ".png"  ||
                 extension == ".dds"  || // Microsoft DirectX Real-time Rendering
                 extension == ".bmp"  || // Raster Graphics Image
                 extension == ".tif"  || // Raster Graphics Image
                 extension == ".tiff" || // Raster Graphics Image
                 extension == ".gif"  || // Bitmap Image Format
                 extension == ".ico"  || // Microsoft Computer Icons
                 extension == ".svg"  )  // XML Vector Graphics Format
            {
                vcxproj.res.images += "        <Image Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\" />"    "\n";
                vcxprojFilters.res.images +=
                    "        <Image Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                        "\n"\
                    "            <Filter>Images</Filter>"                                                                                       "\n"\
                    "        </Image>"                                                                                                          "\n";
            }

            else if ( extension == ".hlsl"     || // Microsoft Direct3D Shaders
                      extension == ".glsl"     || // OpenGL Shaders
                      extension == ".shader"   || // Godot/Unity Shaders
                      extension == ".gdshader" )  // Godot Shaders
            {
                std::string const& stem = entry.path().stem().string();
                std::string const& shaderType = stem.substr( stem.size()-3, 3 );
                vcxproj.res.shaders += "        <FxCompile Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">" "\n";
                     if ( shaderType == ".vs" ) vcxproj.res.shaders += "            <ShaderType>" "Vertex"        "</ShaderType>"               "\n";
                else if ( shaderType == ".ps" ) vcxproj.res.shaders += "            <ShaderType>" "Pixel"         "</ShaderType>"               "\n";
                else if ( shaderType == ".gs" ) vcxproj.res.shaders += "            <ShaderType>" "Geometry"      "</ShaderType>"               "\n";
                else if ( shaderType == ".hs" ) vcxproj.res.shaders += "            <ShaderType>" "Hull"          "</ShaderType>"               "\n";
                else if ( shaderType == ".ds" ) vcxproj.res.shaders += "            <ShaderType>" "Domain"        "</ShaderType>"               "\n";
                else if ( shaderType == ".cs" ) vcxproj.res.shaders += "            <ShaderType>" "Compute"       "</ShaderType>"               "\n";
                else if ( shaderType == ".ms" ) vcxproj.res.shaders += "            <ShaderType>" "Mesh"          "</ShaderType>"               "\n";
                else if ( shaderType == ".as" ) vcxproj.res.shaders += "            <ShaderType>" "Amplification" "</ShaderType>"               "\n";
                else if ( shaderType == ".rs" ) vcxproj.res.shaders += "            <ShaderType>" "RootSignature" "</ShaderType>"               "\n"\
                                                                       "            <ShaderModel>rootsig_1.1</ShaderModel>"                     "\n"\
                                                                       "            <EntryPointName>ROOTSIG</EntryPointName>"                   "\n";
                vcxproj.res.shaders += "        </FxCompile>"                                                                                   "\n";
                vcxprojFilters.res.shaders +=
                    "        <FxCompile Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                    "\n"\
                    "            <Filter>Shaders</Filter>"                                                                                      "\n"\
                    "        </FxCompile>"                                                                                                      "\n";
            }

            else if ( extension == ".vs"   ||
                      extension == ".vert" )
            {
                vcxproj.res.shaders +=
                    "        <FxCompile Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                    "\n"\
                    "            <ShaderType>Vertex</ShaderType>"                                                                               "\n"\
                    "        </FxCompile>"                                                                                                      "\n";
                vcxprojFilters.res.shaders +=
                    "        <FxCompile Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                    "\n"\
                    "            <Filter>Shaders</Filter>"                                                                                      "\n"\
                    "        </FxCompile>"                                                                                                      "\n";
            }

            else if ( extension == ".ps"   ||
                      extension == ".frag" )
            {
                vcxproj.res.shaders +=
                    "        <FxCompile Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                    "\n"\
                    "            <ShaderType>Pixel</ShaderType>"                                                                                "\n"\
                    "        </FxCompile>"                                                                                                      "\n";
                vcxprojFilters.res.shaders +=
                    "        <FxCompile Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                    "\n"\
                    "            <Filter>Shaders</Filter>"                                                                                      "\n"\
                    "        </FxCompile>"                                                                                                      "\n";
            }

            else
            {
                vcxproj.res.nones += "        <None Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\" />"      "\n";
                vcxprojFilters.res.nones +=
                    "        <None Include=\"$(SolutionDir)..\\res\\" + directoriesFromRes[i] + "\\" + filename + "\">"                         "\n"\
                    "            <Filter>Resource Files</Filter>"                                                                               "\n"\
                    "        </None>"                                                                                                           "\n";
            }
        }
    }

    return 0;
}

int32 SolutionGenerator::AddSrcToVcxproj( Project const& project, Vcxproj& vcxproj, Vcxproj& vcxprojFilters ) const
{
    std::string const pathProjectSrc = m_pathSrc + "/" + project.name;
    
    if ( fs::exists( m_pathSrc ) == false ) return 0;
    if ( fs::exists( pathProjectSrc ) == false ) return 0;

    std::vector<std::string> directories { pathProjectSrc };
    std::vector<std::string> directoriesFromSrc { project.name };

    for ( uint32 i = 0; i < directories.size(); i++ )
    {
        for ( fs::directory_entry const& entry : fs::directory_iterator( directories[i] ) )
        {
            if ( entry.is_directory() )
            {
                directories.push_back( directories[i] + "/" + entry.path().filename().string() );
                directoriesFromSrc.push_back( directoriesFromSrc[i] + "\\" + entry.path().filename().string() );
                continue;
            }

        std::string const& filename = entry.path().filename().string();
        std::string const& extension = entry.path().extension().string();

        if ( extension == ".h"   || // C
             extension == ".hh"  || // C++
             extension == ".hpp" || // C++
             extension == ".hxx" || // C++
             extension == ".h++" || // C++
             extension == ".tpp" || // C++ Template Implementation
             extension == ".inl" || // C++ Inline Implementation
             extension == ".ipp" || // C++ Inline Implementation
             extension == ".inc" || // C++ Auto Generated
             extension == ".xsd" )  // C++ XML Schema
        {
            vcxproj.src.clIncludes += "        <ClInclude Include=\"$(SolutionDir)..\\src\\" + directoriesFromSrc[i] + "\\" + filename + "\" />" "\n";
            vcxprojFilters.src.clIncludes +=
                "        <ClInclude Include=\"$(SolutionDir)..\\src\\" + directoriesFromSrc[i] + "\\" + filename + "\">"                         "\n"\
                "            <Filter>Header Files</Filter>"                                                                                      "\n"\
                "        </ClInclude>"                                                                                                           "\n";
        }

        else if ( extension == ".c"    || // C
                  extension == ".cc"   || // C++
                  extension == ".cp"   || // C++
                  extension == ".cpp"  || // C++
                  extension == ".cxx"  || // C++
                  extension == ".c++"  || // C++
                  extension == ".ccm"  || // C++ Module Interface
                  extension == ".cppm" || // C++ Module Interface
                  extension == ".cxxm" || // C++ Module Interface
                  extension == ".c++m" || // C++ Module Interface
                  extension == ".ixx"  || // C++ Module Interface
                  extension == ".def"  || // C++ DLL Attributes
                  extension == ".idl"  || // C++ COM Type Library
                  extension == ".odl"  || // C++ COM Type Library
                  extension == ".asm"  )  // C++ Assembly
        {
            if ( filename == "pch.cpp" )
            {
                vcxproj.src.clCompiles += CLCOMPILE_PCH_CPP( directoriesFromSrc[i], filename );
                continue;
            }

            vcxproj.src.clCompiles += "        <ClCompile Include=\"$(SolutionDir)..\\src\\" + directoriesFromSrc[i] + "\\" + filename + "\" />" "\n";
            vcxprojFilters.src.clCompiles +=
                "        <ClCompile Include=\"$(SolutionDir)..\\src\\" + directoriesFromSrc[i] + "\\" + filename + "\">"                         "\n"\
                "            <Filter>Source Files</Filter>"                                                                                      "\n"\
                "        </ClCompile>"                                                                                                           "\n";
        }
        }
    }

    return 0;
}

int32 SolutionGenerator::Open() const
{
    ShellExecuteA( nullptr, "open", fs::absolute( m_pathIde ).string().c_str(), nullptr, nullptr, SW_SHOWNORMAL );
    return 0;
}


// ===== CREATE ===== //

int32 SolutionGenerator::CreateSolution( std::string const& solutionName, fs::path const& pathExe ) const
{
    // Verifications
    
    if ( fs::exists( m_path ) == false && fs::create_directory( m_path ) == false )
        SG_ERROR( "Couldn't access nor create \'" << m_path << "\'" )

    if ( fs::exists( m_path + "/config/settings.json" ) )
        SG_ERROR( "\'" << m_path << "\' already contains a solution" )

    // Create .gitignore

    CREATE_FILE( m_path + "/.gitignore", ".gitignore", "ide" )

    // Create subfolders ( bin, config, lib, res, src )
    
    CREATE_FOLDER( m_pathBin, "bin", WARNING, SUB )
    CREATE_FOLDER( m_pathConfig, "config", WARNING, SUB )
    CREATE_FOLDER( m_pathLib, "lib", WARNING, SUB )
    CREATE_FOLDER( m_pathRes, "res", WARNING, SUB )
    CREATE_FOLDER( m_pathSrc, "src", WARNING, SUB )

    // Create settings.json

    CREATE_FILE( m_pathConfig + "/settings.json", "config/settings.json", SETTINGS_JSON( solutionName, GenerateGuid() ) )
    
    // Create make.bat & clear.bat

    CREATE_FILE( m_pathBin + "/make.bat", "bin/make.bat", "SolutionGenerator.exe -bp -make\nPAUSE" )
    CREATE_FILE( m_pathBin + "/clear.bat", "bin/clear.bat", "SolutionGenerator.exe -bp -clear\nPAUSE" )

    // Copy SolutionGenerator.exe

    if ( fs::exists( m_pathBin + "/SolutionGenerator.exe" ) == false )
    {
        std::error_code error;
        fs::copy( pathExe.filename(), m_pathBin + "/SolutionGenerator.exe", error );
        if ( error ) return 1;

        SG_SUBSUCCESS( "bin/" << pathExe.filename().string() << " was created" )
    }
    
    // Success
    
    SG_SUCCESS( "Solution \'" << solutionName << "\' created" )

    return 0;
}

int32 SolutionGenerator::CreateProject( std::string const& projectName, Property properties )
{
    // Verifications
    
    if ( properties.HasA( Property::LIB | Property::WINDOW ) )
    {
        std::string input;
        SG_INPUT( "Do you want project \'" << projectName << "\' to be a static library (lib) or a window project (window) ? (it can't be both)", input )

        if ( input != "lib"    ) properties.Remove( Property::LIB );
        if ( input != "window" ) properties.Remove( Property::WINDOW );

        SG_OUTPUT( "Project \'" << projectName << "\' will be a " << ( properties.HasO( Property::LIB ) ? "static library (lib)" : properties.HasO( Property::WINDOW ) ? "window project (window)" : "console project" ) << )
    }

    // Update settings.json
    
    if ( m_settingsJson["projects"].contains( projectName ) )
        SG_ERROR( "Project \'" << projectName << "\' already exists in the solution" )

    std::string projectGuid;
    do projectGuid = GenerateGuid();
    while ( m_settingsJson["projects"].contains( projectGuid ) );

    m_settingsJson["projects"][projectGuid] = nlohmann::json::parse( PROJECT_JSON( projectName ) );
    m_settingsJson["projects"][projectGuid]["property-pch"]    = properties.HasO( Property::PCH );
    m_settingsJson["projects"][projectGuid]["property-vcpkg"]  = properties.HasO( Property::VCPKG );
    m_settingsJson["projects"][projectGuid]["property-lib"]    = properties.HasO( Property::LIB );
    m_settingsJson["projects"][projectGuid]["property-window"] = properties.HasO( Property::WINDOW );

    m_settingsJson["projects_name_to_guid"][projectName] = projectGuid;

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    SG_SUBSUCCESS( "Project \'" << projectName << "\' added to settings.json" )

    // Create Project's res & src
    
    std::string const pathProjectRes = m_pathRes + "/" + projectName;
    std::string const pathProjectSrc = m_pathSrc + "/" + projectName;
    
    CREATE_FOLDER( pathProjectRes, "res/" << projectName, WARNING, SUB )
    CREATE_FOLDER( pathProjectSrc, "src/" << projectName, WARNING, SUB )

    if ( properties.HasO( Property::PCH ) )
    {
        CREATE_FILE( pathProjectSrc + "/pch.h", "pch.h", ( properties.HasO( Property::WINDOW ) ? PCH_H_WINDOW : PCH_H ) )
        CREATE_FILE( pathProjectSrc + "/pch.cpp", "pch.cpp", PCH_CPP )

        if ( properties.HasntA( Property::LIB ) )
        {
            CREATE_FILE( pathProjectSrc + "/main.h", "main.h", MAIN_H )
            CREATE_FILE( pathProjectSrc + "/main.cpp", "main.cpp", ( properties.HasO( Property::WINDOW ) ? MAIN_CPP_PCH_WINDOW : MAIN_CPP_PCH ) )
        }
    }
    else if ( properties.HasntA( Property::LIB ) )
    {
        CREATE_FILE( pathProjectSrc + "/main.h", "main.h", MAIN_H )
        CREATE_FILE( pathProjectSrc + "/main.cpp", "main.cpp", ( properties.HasO( Property::WINDOW ) ? MAIN_CPP_WINDOW : MAIN_CPP ) )
    }

    // Create vcpkg-configuration.json & Project's vcpkg.json

    if ( properties.HasO( Property::VCPKG ) )
    {
    
        std::string const pathProjectConfig = m_pathConfig + "/" + projectName;

        std::string pathFile;

        pathFile = m_pathConfig + "/vcpkg-configuration.json";
        if ( fs::exists( pathFile ) == false )
            CREATE_FILE( pathFile, "config/vcpkg-configuration.json", VCPKG_CONFIGURATION )

        CREATE_FOLDER( pathFile, "config/" + projectName, ERROR, SUB )

        pathFile = pathProjectConfig + "/vcpkg.json";
        CREATE_FILE( pathFile, "config/" + projectName + "/vcpkg.json", VCPKG_JSON )
    }

    // Create make-project.bat

    if ( properties.HasntA( Property::LIB ) )
    {
        std::string projectNameLc = projectName;
        std::ranges::transform( projectNameLc.begin(), projectNameLc.end(), projectNameLc.begin(), ToLowercase );

        std::string const makeFilename = "make-" + projectNameLc + ".bat";
        
        CREATE_FILE( m_pathBin + "/" + makeFilename, makeFilename,
            "SolutionGenerator.exe -bp -make " << projectGuid << "\nPAUSE";
        )
    }

    // Success
    
    SG_SUCCESS( "Project \'" << projectName << "\' created successfully" )

    return 0;
}


// ===== EDIT ===== //

int32 SolutionGenerator::RenameSolution( std::string const& newSolutionName )
{
    // Verifications
    
    if ( m_settingsJson["solution_name"] == newSolutionName )
    {
        SG_WARNING( << newSolutionName << " is already the solution's name" )
        return 0;
    }

    // Update settings.json
    
    m_settingsJson["solution_name"] = newSolutionName;

    // Success

    SG_SUCCESS( "Solution \'" << m_settingsJson["solution_name"] << "\' was renamed to " << newSolutionName << )
    
    return 0;
}

int32 SolutionGenerator::RenameProject( std::string const& projectInput, std::string const& newProjectName )
{
    // Project's Name & Guid & Json

    int32 error;
    auto [ oldProjectName, projectGuid, projectJson ] = GetProject( projectInput, error );
    if ( error ) return error;

    // Verifications

    if ( newProjectName == oldProjectName )
    {
        SG_WARNING( << newProjectName << "is already the project's name" )
        return 0;
    }

    if ( m_settingsJson["projects_name_to_guid"].contains( newProjectName ) )
        SG_ERROR( "Project \'" << newProjectName << "\' already exists in the solution" )

    // Update Project's config & res & src
    
    std::error_code error2;

    if ( projectJson["property-vcpkg"] )
        RENAME_FOLDER_FILE( m_pathConfig + "/" + oldProjectName, m_pathConfig + "/" + newProjectName, "config/" << oldProjectName, "config/" << newProjectName <<, error2, WARNING, SUB )

    RENAME_FOLDER_FILE( m_pathRes + "/" + oldProjectName, m_pathRes + "/" + newProjectName, "res/" << oldProjectName, "res/" << newProjectName <<, error2, WARNING, SUB )
    RENAME_FOLDER_FILE( m_pathSrc + "/" + oldProjectName, m_pathSrc + "/" + newProjectName, "src/" << oldProjectName, "src/" << newProjectName <<, error2, WARNING, SUB )

    // Update make-project.bat

    if ( projectJson["property-lib"] == false )
    {
        std::string oldProjectNameLc = oldProjectName;
        std::string newProjectNameLc = newProjectName;
        std::ranges::transform( oldProjectNameLc.begin(), oldProjectNameLc.end(), oldProjectNameLc.begin(), ToLowercase );
        std::ranges::transform( newProjectNameLc.begin(), newProjectNameLc.end(), newProjectNameLc.begin(), ToLowercase );

        std::string const oldMakeFilename = "make-" + oldProjectNameLc + ".bat";
        std::string const newMakeFilename = "make-" + newProjectNameLc + ".bat";

        RENAME_FOLDER_FILE( m_pathBin + "/" + oldMakeFilename, m_pathBin + "/" + newMakeFilename, "bin/" << oldMakeFilename, "bin/" << newMakeFilename <<, error2, WARNING, SUB )
    }
    
    // Update settings.json

    projectJson["name"] = newProjectName;
    
    m_settingsJson["projects_name_to_guid"][newProjectName] = projectGuid;
    m_settingsJson["projects_name_to_guid"].erase( oldProjectName );

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    // Success
    
    SG_SUCCESS( "Project \'" << oldProjectName << "\' was renamed to " << newProjectName << )

    return 0;
}


int32 SolutionGenerator::AddDependencies( std::string const& projectInput, std::vector<std::string> const& dependencyInputs )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Adding Each Dependency
    
    for ( std::string const& dependencyInput : dependencyInputs )
        if ( error = AddDependency( project, dependencyInput ); error )
            return error;

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    return 0;
}

int32 SolutionGenerator::AddDependency( Project& project, std::string const& dependencyInput )
{
    // New Dependency's Name & Guid & Json
    
    int32 error;
    auto [ dependencyName, dependencyGuid, dependencyJson ] = GetProject( dependencyInput, error );
    if ( error ) return error;

    // Verifications

    for ( nlohmann::json const& currentDependencyGuid : project.json["dependencies"] )
    {
        if ( static_cast<std::string>( currentDependencyGuid ) == dependencyGuid )
        {
            SG_WARNING( "Project \'" << dependencyName << "\' is already a dependency of project \'" << project.name << "\'" )
            return 0;
        }
    }

    // std::vector<std::string> newDependencyDependencies = newDependencyJson["dependencies"];
    // TODO ERROR_IF_LOG( std::find( dependencyDependencies.begin(), dependencyDependencies.end(), projectName ) != dependencyDependencies.end(), "Projects can't have looping dependencies (project " + dependency + " already depends on project " + projectName + ")\n" )

    if ( dependencyName == project.name )
    {
        SG_WARNING( "A project (\'" << project.name << "\') can't depend on itself" )
        return 0;
    }

    if ( dependencyJson["property-lib"] == false )
    {
        SG_WARNING( "Project \'" << dependencyName << "\' can't be added as a dependency because it's not a library (lib) project" )
        return 0;
    }
    
    // Update settings.json

    if ( dependencyJson["property-vcpkg"] && project.json["property-vcpkg"] == false )
    {
        error = EnablePropertyVcpkg( project, 2 );
        if ( error ) return error;
    }

    project.json["dependencies"].push_back( dependencyGuid );
    dependencyJson["dependents"].push_back( project.guid );

    // Success
    
    SG_SUCCESS( "Project \'" << project.name << "\' now depends on project \'" << dependencyName << "\'" )

    return 0;
}

int32 SolutionGenerator::RemoveDependencies( std::string const& projectInput, std::vector<std::string> const& dependencyInputs )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Removing Each Dependency
    
    for ( std::string const& dependencyInput : dependencyInputs )
        if ( error = RemoveDependency( project, dependencyInput ); error )
            return error;

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    return 0;
}

int32 SolutionGenerator::RemoveDependency( Project& project, std::string const& dependencyInput )
{
    // New Dependency's Name & Guid & Json
    
    int32 error;
    auto [ dependencyName, dependencyGuid, dependencyJson ] = GetProject( dependencyInput, error );
    if ( error ) return error;

    // Verifications

    bool8 exists = false;
    for ( nlohmann::json const& currentDependencyGuid : project.json["dependencies"] )
    {
        if ( static_cast<std::string>( currentDependencyGuid ) != dependencyGuid ) continue;
        exists = true;
        break;
    }
    if ( exists == false )
    {
        SG_WARNING( "Project \'" << dependencyName << "\' is not a dependency of project \'" << project.name << "\'" )
        return 0;
    }

    // Update settings.json
    
    project.json["dependencies"].erase( dependencyGuid );
    dependencyJson["dependents"].erase( project.guid );

    // Success
    
    SG_SUCCESS( "Project \'" << project.name << "\' now doesn't depend on project \'" << dependencyName << "\'" )

    return 0;
}


int32 SolutionGenerator::AddProperties( std::string const& projectInput, Property properties )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Current Properties
    
    bool8 const pch = project.json["property-pch"];
    bool8 const vcpkg = project.json["property-vcpkg"];
    bool8 const lib = project.json["property-lib"];
    bool8 const window = project.json["property-window"];

    // Verifications
    
    if ( properties.HasA( Property::LIB | Property::WINDOW ) )
        SG_ERROR( "Project \'" << project.name << "\' can't both be a static library (lib) and a window project (window)" ) // TODO CHANGE TO WARNING AND ASK INPUT
    
    if ( window && properties.HasO( Property::LIB ) )
    {
        SG_WARNING( "Could not turn project \'" << project.name << "\' into a static library (lib) because it is a window project (window)" )
        properties.Remove( Property::LIB );
    }

    if ( lib && properties.HasO( Property::WINDOW ) )
    {
        SG_WARNING( "Could not turn project \'" << project.name << "\' into a window project (window) because it is a static library (lib)" )
        properties.Remove( Property::WINDOW );
    }

    // Pch

    if ( properties.HasO( Property::PCH ) )
    {
        if ( pch ) SG_WARNING( "Pch already enabled for project \'" << project.name << "\'" )
        else CHECK_ERROR( EnablePropertyPch( project, window || properties.HasO( Property::WINDOW ), 1 ), error )
    }

    // Vcpkg

    if ( properties.HasO( Property::VCPKG ) )
    {
        if ( vcpkg ) SG_WARNING( "Vcpkg already enabled for project \'" << project.name << "\'" )
        else CHECK_ERROR( EnablePropertyVcpkg( project, 1 ), error )
    }

    // Lib

    if ( properties.HasO( Property::LIB ) )
    {
        if ( lib ) SG_WARNING( "Project \'" << project.name << "\' is already a static library (lib)" )
        else CHECK_ERROR( EnablePropertyLib( project, 1 ), error )
    }

    // Window

    if ( properties.HasO( Property::WINDOW ) )
    {
        if ( window ) SG_WARNING( "Project \'" << project.name << "\' is already a window project (window)" )
        else CHECK_ERROR( EnablePropertyWindow( project, 1 ), error )
    }

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    return 0;
}

int32 SolutionGenerator::EnablePropertyPch( Project& project, bool8 const window, uint8 const printStatus ) const
{
    // Create Project's pch.h & pch.cpp
    
    std::string const pathProjectSrc = m_pathSrc + "/" + project.name;

    std::string pathFile;

    pathFile = pathProjectSrc + "/pch.h";
    if ( fs::exists( pathFile ) == false )
        CREATE_FILE( pathFile, "src/" + project.name + "/pch.h", ( window ? PCH_H_WINDOW : PCH_H ) )

    pathFile = pathProjectSrc + "/pch.cpp";
    if ( fs::exists( pathFile ) == false )
        CREATE_FILE( pathFile, "src/" + project.name + "/pch.cpp", PCH_CPP )

    // Update settings.json
    
    project.json["property-pch"] = true;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Pch enabled for project \'" << project.name << "\'" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Pch enabled for project \'" << project.name << "\'" )

    return 0;
}

int32 SolutionGenerator::EnablePropertyVcpkg( Project& project, uint8 const printStatus )
{
    // Create vcpkg-configuration.json & Project's vcpkg.json
    
    std::string const pathProjectConfig = m_pathConfig + "/" + project.name;

    std::string pathFile;

    pathFile = m_pathConfig + "/vcpkg-configuration.json";
    if ( fs::exists( pathFile ) == false )
        CREATE_FILE( pathFile, "config/vcpkg-configuration.json", VCPKG_CONFIGURATION )

    CREATE_FOLDER( pathFile, "config/" + project.name, ERROR, SUB )

    pathFile = pathProjectConfig + "/vcpkg.json";
    CREATE_FILE( pathFile, "config/" + project.name + "/vcpkg.json", VCPKG_JSON )

    // Update settings.json

    project.json["property-vcpkg"] = true;

    // Enable Vcpkg for dependents
    
    for ( nlohmann::json const& dependentGuid : project.json["dependents"] )
    {
        if ( m_settingsJson["projects"][dependentGuid]["property-vcpkg"] ) continue;
        Project dependent { m_settingsJson["projects"][dependentGuid]["name"], dependentGuid, m_settingsJson["projects"][dependentGuid] };
        int32 error;
        CHECK_ERROR( EnablePropertyVcpkg( dependent, printStatus ? 2 : 0 ), error )
    }

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Vcpkg enabled for project \'" << project.name << "\'" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Vcpkg enabled for project \'" << project.name << "\'" )

    return 0;
}

int32 SolutionGenerator::EnablePropertyLib( Project& project, uint8 const printStatus ) const
{
    // Delete make-project.bat
    
    std::string projectNameLc = project.name;
    std::ranges::transform( projectNameLc.begin(), projectNameLc.end(), projectNameLc.begin(), ToLowercase );

    std::string const makeFilename = "make-" + projectNameLc + ".bat";

    std::error_code error;
    DELETE_FILE( m_pathBin + "/" + makeFilename, "bin/" + makeFilename, error, WARNING, SUB )

    // Update settings.json
    
    project.json["property-lib"] = true;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Project \'" << project.name << "\' turned into a static library (lib)" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Project \'" << project.name << "\' turned into a static library (lib)" )
    
    return 0;
}

int32 SolutionGenerator::EnablePropertyWindow( Project& project, uint8 const printStatus ) const
{
    // Update settings.json
    
    project.json["property-window"] = true;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Project \'" << project.name << "\' turned into a window project (window)" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Project \'" << project.name << "\' turned into a window project (window)" )

    return 0;
}

int32 SolutionGenerator::RemoveProperties( std::string const& projectInput, Property const properties )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Current Properties
    
    bool8 const pch = project.json["property-pch"];
    bool8 const vcpkg = project.json["property-vcpkg"];
    bool8 const lib = project.json["property-lib"];
    bool8 const window = project.json["property-window"];

    // Pch

    if ( properties.HasO( Property::PCH ) )
    {
        if ( pch == false ) SG_WARNING( "Pch already disabled for project \'" << project.name << "\'" )
        else CHECK_ERROR( DisablePropertyPch( project, 1 ), error )
    }

    // Vcpkg

    if ( properties.HasO( Property::VCPKG ) )
    {
        if ( vcpkg == false ) SG_WARNING( "Vcpkg already disabled for project \'" << project.name << "\'" )
        else CHECK_ERROR( DisablePropertyVcpkg( project, 1 ), error )
    }

    // Lib

    if ( properties.HasO( Property::LIB ) )
    {
        if ( lib == false ) SG_WARNING( "Project \'" << project.name << "\' is not a static library (lib)" )
        else CHECK_ERROR( DisablePropertyLib( project, 1 ), error )
    }

    // Window

    if ( properties.HasO( Property::WINDOW ) )
    {
        if ( window == false ) SG_WARNING( "Project \'" << project.name << "\' is not a window project (window)" )
        else CHECK_ERROR( DisablePropertyWindow( project, 1 ), error )
    }

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    return 0;
}

int32 SolutionGenerator::DisablePropertyPch( Project& project, uint8 const printStatus ) const
{
    // Verifications
    
    std::string input;
    SG_INPUT( "Do you want to delete the pch.h and pch.cpp files ? (o/n)", input )

    if ( input == "o" || input == "O" )
    {
        // Delete Project's pch.h & pch.cpp

        std::string const pathProjectSrc = m_pathSrc + "/" + project.name;

        std::error_code error;

        DELETE_FILE( pathProjectSrc + "/pch.h", "src/" << project.name << "/pch.h", error, WARNING, SUB )
        DELETE_FILE( pathProjectSrc + "/pch.cpp", "src/" << project.name << "/pch.cpp", error, WARNING, SUB )
    }

    // Update settings.json
    
    project.json["property-pch"] = false;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Pch disabled for project \'" << project.name << "\'" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Pch disabled for project \'" << project.name << "\'" )

    return 0;
}

int32 SolutionGenerator::DisablePropertyVcpkg( Project& project, uint8 const printStatus )
{
    // Verifications

    std::vector<std::string> dependenciesGuid = project.json["dependencies"];
    
    for ( std::string const& dependencyGuid : dependenciesGuid )
    {
        if ( m_settingsJson["projects"][dependencyGuid]["property-vcpkg"] )
        {
            SG_WARNING( "Could not disable vcpkg property for project \'" << project.name << "\' because it depends on project \'" << m_settingsJson["projects"][dependencyGuid]["name"] << "\' which requires vcpkg property" )
            return 0;
        }
    }
    
    // Delete Project's vcpkg.json

    std::string const pathProjectConfig = m_pathConfig + "/" + project.name;

    std::error_code error;
    DELETE_FOLDER( pathProjectConfig, "config/" + project.name, error, WARNING, SUB )

    // Update settings.json
    
    project.json["property-vcpkg"] = false;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Vcpkg disabled for project \'" << project.name << "\'" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Vcpkg disabled for project \'" << project.name << "\'" )

    return 0;
}

int32 SolutionGenerator::DisablePropertyLib( Project& project, uint8 const printStatus ) const
{
    // Create make-project.bat
    
    std::string projectNameLc = project.name;
    std::ranges::transform( projectNameLc.begin(), projectNameLc.end(), projectNameLc.begin(), ToLowercase );

    std::string const makeFilename = "make-" + projectNameLc + ".bat";
        
    CREATE_FILE( m_pathBin + "/" + makeFilename, "bin/" + makeFilename,
        "SolutionGenerator.exe -bp -make " << project.guid << "\nPAUSE";
    )

    // Update settings.json
    
    project.json["property-lib"] = false;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Project \'" << project.name << "\' turned into a console project" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Project \'" << project.name << "\' turned into a console project" )
    
    return 0;
}

int32 SolutionGenerator::DisablePropertyWindow( Project& project, uint8 const printStatus ) const
{
    // Update settings.json
    
    project.json["property-window"] = false;

    // Success

    if ( printStatus == 1 ) SG_SUCCESS( "Project \'" << project.name << "\' turned into a console project" )
    else if ( printStatus == 2 ) SG_SUBSUCCESS( "Project \'" << project.name << "\' turned into a console project" )

    return 0;
}


int32 SolutionGenerator::SetStartupProject( std::string const& projectInput )
{
    // Project's Name & Guid & Json

    int32 error;
    auto [ projectGuid, projectName, projectJson ] = GetProject( projectInput, error );
    if ( error ) return error;

    // Verifications

    if ( projectJson["property-lib"] )
    {
        SG_WARNING( "Could not set project \'" << projectName << "\' as startup project because it's a static library" )
        return 0;
    }

    // Startup
    
    if ( m_settingsJson["startup_project"] == projectGuid ) SG_WARNING( "Startup project already set to \'" << projectName << "\'" )
    else m_settingsJson["startup_project"] = projectGuid;

    return 0;
}


int32 SolutionGenerator::AddPortsVcpkg( std::string const& projectInput, std::vector<std::string> const& ports )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Verifications

    if ( project.json["property-vcpkg"] == false )
    {
        std::string input;
        SG_INPUT( "Vcpkg property not enabled for project \'" << project.name << "\'. Do you want to enable it ? (o/n)", input )
        if ( input != "o" && input != "O" ) { SG_OUTPUT( "addVcpkgPort aborted" ) return 0; }
        CHECK_ERROR( EnablePropertyVcpkg( project, 2 ), error )
    }

    // Project's Vcpkg Config
    
    std::string const pathConfigVcpkg = m_pathConfig + "/" + project.name + "/vcpkg.json";

    std::ifstream file( pathConfigVcpkg );
    nlohmann::json vcpkgJson = nlohmann::json::parse( file );
    file.close();

    // Add Each Port

    for ( std::string const& port : ports )
        if ( int32 const error2 = AddPortVcpkg( project, vcpkgJson, port ); error2 )
            return error2;

    EDIT_FILE( pathConfigVcpkg, std::setw(4) << vcpkgJson )

    return 0;
}

int32 SolutionGenerator::AddPortVcpkg( Project const& project, nlohmann::json& vcpkgJson, std::string const& port ) const
{
    // Verifications

    for ( nlohmann::json const& currentPort : vcpkgJson["dependencies"] )
    {
        if ( currentPort == port )
        {
            SG_WARNING( "Port \'" + port + "\' already added to project \'" << project.name << "\'" )
            return 0;
        }
    }

    // Update vcpkg.json
    
    vcpkgJson["dependencies"].push_back( port );

    // Success
    
    SG_SUCCESS( "Port \'" << port << "\' added to project \'" << project.name << "\'" )
    
    return 0;
}

int32 SolutionGenerator::RemovePortsVcpkg( std::string const& projectInput, std::vector<std::string> const& ports )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Verifications

    if ( project.json["property-vcpkg"] == false )
    {
        std::string input;
        SG_INPUT( "Vcpkg property not enabled for project \'" << project.name << "\'. Do you want to enable it ? (o/n)", input )
        if ( input != "o" && input != "O" ) { SG_OUTPUT( "removeVcpkgPort aborted" ) return 0; }
        CHECK_ERROR( EnablePropertyVcpkg( project, 2 ), error )
        return 0;
    }

    // Project's Vcpkg Config
    
    std::string const pathConfigVcpkg = m_pathConfig + "/" + project.name + "/vcpkg.json";

    std::ifstream file( pathConfigVcpkg );
    nlohmann::json vcpkgJson = nlohmann::json::parse( file );
    file.close();

    // Add Each Port

    for ( std::string const& port : ports )
        if ( int32 const error2 = RemovePortVcpkg( project, vcpkgJson, port ); error2 )
            return error2;

    EDIT_FILE( pathConfigVcpkg, std::setw(4) << vcpkgJson )

    return 0;
}

int32 SolutionGenerator::RemovePortVcpkg( Project const& project, nlohmann::json& vcpkgJson, std::string const& port ) const
{
    // Verifications

    bool8 exists = false;
    for ( nlohmann::json const& currentPort : vcpkgJson["dependencies"] )
    {
        if ( currentPort != port ) continue;
        exists = true;
        break;
    }
    if ( exists == false )
    {
        SG_WARNING( "Project \'" << project.name << "\' does not have port \'" << port << "\'" )
        return 0;
    }

    // Update vcpkg.json
    
    vcpkgJson["dependencies"].erase( port );

    // Success
    
    SG_SUCCESS( "Port \'" << port << "\' removed from project \'" << project.name << "\'" )
    
    return 0;
}


// ===== DELETE ===== //

int32 SolutionGenerator::DeleteSolution()
{
    // Verifications

    std::string input;
    SG_INPUT( "Are you sure that you want to delete the solution ? (o/n)", input )

    if ( input != "o" && input != "O" )
    {
        SG_OUTPUT( "Solution deletion aborted" )
        return 0;
    }

    SG_INPUT( "Do you want to delete everything ? (o/n)", input )
    bool8 const deleteEverything = input == "o" || input == "O";

    // Delete .gitignore

    std::error_code error;
    DELETE_FILE( m_path + "/.gitignore", ".gitignore", error, WARNING, SUB )
    
    // Delete subfolders ( bin, config, ide )
    
    DELETE_FOLDER( m_pathBin, "bin", error, WARNING, SUB )
    DELETE_FOLDER( m_pathConfig, "config", error, WARNING, SUB )
    DELETE_FOLDER( m_pathIde, "ide", error, WARNING, SUB )

    // Delete subfolders ( res, src )

    if ( deleteEverything )
    {
        DELETE_FOLDER( m_pathLib, "lib", error, WARNING, SUB )
        DELETE_FOLDER( m_pathRes, "res", error, WARNING, SUB )
        DELETE_FOLDER( m_pathSrc, "src", error, WARNING, SUB )
    }
    else
    {
        SG_INPUT( "Do you want to delete the lib folder ? (o/n)", input )
        if ( input == "o" || input == "O" ) DELETE_FOLDER( m_pathLib, "lib", error, WARNING, SUB )

        SG_INPUT( "Do you want to delete the res folder ? (o/n)", input )
        if ( input == "o" || input == "O" ) DELETE_FOLDER( m_pathRes, "res", error, WARNING, SUB )

        SG_INPUT( "Do you want to delete the src folder ? (o/n)", input )
        if ( input == "o" || input == "O" ) DELETE_FOLDER( m_pathSrc, "src", error, WARNING, SUB )
    }

    // Success
    
    SG_SUCCESS( "Solution \'" << std::string( m_settingsJson["solution_name"] ) << "\' deleted" )

    return 0;
}

int32 SolutionGenerator::DeleteProject( std::string const& projectInput )
{
    // Project's Name & Guid & Json

    int32 error;
    Project project = GetProject( projectInput, error );
    if ( error ) return error;

    // Verifications

    std::string input;
    SG_INPUT( "Are you sure that you want to delete the project " << project.name << " ? (o/n)", input )

    if ( input != "o" && input != "O" )
    {
        SG_OUTPUT( "Project " << project.name << " deletion aborted" )
        return 0;
    }

    // Remove Dependents & Dependencies

    for ( nlohmann::json& dependentGuid : project.json["dependents"] )
    {
        nlohmann::json& dependentJson = m_settingsJson["projects"][dependentGuid];
        project.json["dependents"].erase( dependentGuid );
        dependentJson["dependencies"].erase( project.guid );
        SG_SUBSUCCESS( "Project \'" << dependentJson["name"] << "\' now doesn't depend on project \'" << project.name << "\'" )
    }

    for ( nlohmann::json& dependencyGuid : project.json["dependencies"] )
    {
        nlohmann::json& dependencyJson = m_settingsJson["projects"][dependencyGuid];
        project.json["dependencies"].erase( dependencyGuid );
        dependencyJson["dependents"].erase( project.guid );
        SG_SUBSUCCESS( "Project \'" << project.name << "\' now doesn't depend on project \'" << dependencyJson["name"] << "\'" )
    }

    // Delete Project's res & src
    
    std::error_code error2;
    DELETE_FOLDER( m_pathRes + "/" + project.name, "res/" << project.name, error2, WARNING, SUB )
    DELETE_FOLDER( m_pathSrc + "/" + project.name, "src/" << project.name, error2, WARNING, SUB )

    // Delete Project's config

    if ( project.json["property-vcpkg"] )
        DELETE_FOLDER( m_pathConfig + "/" + project.name, "config/" << project.name, error2, WARNING, SUB )

    // Delete make-project.bat

    if ( project.json["property-lib"] == false )
    {
        std::string projectNameLc = project.name;
        std::ranges::transform( projectNameLc.begin(), projectNameLc.end(), projectNameLc.begin(), ToLowercase );

        std::string const makeFilename = "make-" + projectNameLc + ".bat";

        DELETE_FILE( m_pathBin + "/" + makeFilename, "bin/make-" << project.name << ".bat", error2, WARNING, SUB )
    }

    // Update settings.json

    m_settingsJson["projects"].erase( project.guid );
    m_settingsJson["projects_name_to_guid"].erase( project.name );

    if ( m_settingsJson["startup_project"] == project.guid )
    {
        m_settingsJson["startup_project"] = "";
        for ( auto const& projectElement : m_settingsJson["projects"].items() )
        {
            if ( projectElement.value()["property-lib"] ) continue;
            m_settingsJson["startup_project"] = projectElement.key();
            break;
        }
    }

    EDIT_FILE( m_pathSettings, std::setw(4) << m_settingsJson )

    SG_SUBSUCCESS( "Project \'" << project.name << "\' removed from settings.json" )

    // Success
    
    SG_SUCCESS( "Project \'" << project.name << "\' deleted" )
    
    return 0;
}


// ===== INTERNAL ===== //

std::string SolutionGenerator::GenerateGuid()
{
    std::string result;
    Utils::NumberToHex( rand(), result );
    Utils::NumberToHex( rand(), result );
    result += '-';
    Utils::NumberToHex( rand(), result );
    result += '-';
    Utils::NumberToHex( rand(), result );
    result += '-';
    Utils::NumberToHex( rand(), result );
    result += '-';
    Utils::NumberToHex( rand(), result );
    Utils::NumberToHex( rand(), result );
    Utils::NumberToHex( rand(), result );
    return result;
}

bool8 SolutionGenerator::IsProjectGuid( std::string const& projectInput )
{
    if ( projectInput.size() != 36 ) return false;
    
    uint8 const sizes[] = { 8, 4, 4, 4, 12 };

    uint32 i = 0;
    for ( uint8 j = 0; true; j++ )
    {
        for ( uint8 k = 0; k < sizes[j]; k++ )
        {
            char8 const c = projectInput[i++];
            if ( ( '0' <= c && c <= '9' ) || ( 'A' <= c && c <= 'Z' ) ) continue;
            return false;
        }

        if ( j == 4 ) break;

        if ( projectInput[i++] != '-' ) return false;
    }

    return true;
}

SolutionGenerator::Project SolutionGenerator::GetProject( std::string const& projectInput, int32& error )
{
    std::string projectName;
    std::string projectGuid;
    
    if ( IsProjectGuid( projectInput ) )
    {
        projectGuid = projectInput;
        if ( m_settingsJson["projects"].contains( projectGuid ) == false )
        {
            Project result { "", "", m_settingsJson };
            SG_ERROR_ARG( "Project \'" << projectInput << "\' doesn't exist in the solution", result )
        }
        projectName = m_settingsJson["projects"][projectGuid]["name"];
    }
    else
    {
        projectName = projectInput;
        if ( m_settingsJson["projects_name_to_guid"].contains( projectName ) == false )
        {
            Project result { "", "", m_settingsJson };
            SG_ERROR_ARG( "Project \'" << projectInput << "\' doesn't exist in the solution", result )
        }
        projectGuid = m_settingsJson["projects_name_to_guid"][projectName];
    }

    error = 0;
    return { projectName, projectGuid, m_settingsJson["projects"][projectGuid] };
}
