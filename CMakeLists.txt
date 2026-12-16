cmake_minimum_required(VERSION 3.16)
project(orbital_station LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(MSVC)
    add_compile_options(/permissive- /utf-8)
endif()

add_executable(orbital_station
    src/Module.cpp
    src/Station.cpp
    src/Environment.cpp
    src/ExternalObject.cpp
    src/CommandCenter.cpp
    src/StationMediator.cpp
    src/StationFacade.cpp
    src/Command.cpp
    src/Chain.cpp
    src/Logging.cpp
    src/main.cpp
)

target_include_directories(orbital_station PRIVATE include)