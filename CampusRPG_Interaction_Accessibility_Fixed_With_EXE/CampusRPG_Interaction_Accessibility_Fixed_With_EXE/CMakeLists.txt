cmake_minimum_required(VERSION 3.24)

project(CampusRPGAdventure VERSION 1.0.0 LANGUAGES C CXX)

option(CAMPUSRPG_BUILD_GAME "Build the SFML graphical game" ON)
option(CAMPUSRPG_BUILD_TESTS "Build core unit tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(CTest)
find_package(Threads REQUIRED)

add_library(campus_core STATIC
    src/Core.cpp
)
target_include_directories(campus_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(campus_core PUBLIC cxx_std_17)

add_library(campus_services STATIC
    src/Services.cpp
)
target_include_directories(campus_services PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(campus_services PUBLIC Threads::Threads)

add_library(campus_network STATIC
    src/Network.cpp
)
target_include_directories(campus_network PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
if(WIN32)
    target_link_libraries(campus_network PUBLIC ws2_32)
endif()

if(CAMPUSRPG_BUILD_GAME)
    include(FetchContent)

    # SFML is built from source so the compiler/ABI always matches the local toolchain.
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(SFML)

    # SQLite 3.53.3 amalgamation (official sqlite.org source package).
    FetchContent_Declare(
        sqlite_amalgamation
        URL https://sqlite.org/2026/sqlite-amalgamation-3530300.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(sqlite_amalgamation)

    add_library(sqlite3 STATIC "${sqlite_amalgamation_SOURCE_DIR}/sqlite3.c")
    target_include_directories(sqlite3 PUBLIC "${sqlite_amalgamation_SOURCE_DIR}")
    if(MSVC)
        target_compile_options(sqlite3 PRIVATE /W0)
    else()
        target_compile_options(sqlite3 PRIVATE -w)
    endif()

    add_library(campus_database STATIC
        src/Database.cpp
    )
    target_include_directories(campus_database PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(campus_database PUBLIC campus_core sqlite3)

    add_executable(CampusRPG
        src/main.cpp
        src/GameApp.cpp
        src/UI.cpp
    )
    target_include_directories(CampusRPG PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(CampusRPG PRIVATE
        campus_core
        campus_database
        campus_services
        campus_network
        sfml-graphics
        sfml-window
        sfml-system
        sfml-audio
    )

    add_executable(CampusRPGServer
        src/server_main.cpp
    )
    target_link_libraries(CampusRPGServer PRIVATE campus_network)

    add_custom_command(TARGET CampusRPG POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/assets"
                "$<TARGET_FILE_DIR:CampusRPG>/assets"
        COMMENT "Copying game assets"
    )

    if(WIN32)
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            set(OPENAL_DLL "${sfml_SOURCE_DIR}/extlibs/bin/x64/openal32.dll")
        else()
            set(OPENAL_DLL "${sfml_SOURCE_DIR}/extlibs/bin/x86/openal32.dll")
        endif()
        if(EXISTS "${OPENAL_DLL}")
            add_custom_command(TARGET CampusRPG POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${OPENAL_DLL}"
                        "$<TARGET_FILE_DIR:CampusRPG>/openal32.dll"
                COMMENT "Copying OpenAL runtime"
            )
        endif()
    endif()

    set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT CampusRPG)
endif()

if(CAMPUSRPG_BUILD_TESTS)
    add_executable(CampusRPGCoreTests tests/core_tests.cpp)
    target_link_libraries(CampusRPGCoreTests PRIVATE campus_core)
    add_test(NAME CampusRPGCoreTests COMMAND CampusRPGCoreTests)
endif()
