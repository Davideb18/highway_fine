#   FILE: CMakeLists.txt
#   Author: Davide Berno
#   ID: 2140111
#
#   This configuration file dictates the rules for compiling and linking the "HighwayTutor" project.
#   The system is structured into:
#   - INDEPENDENT LIBRARIES such as:    Highway, RandomSim and Multa
#   - DEPENDENT LIBRARIES such as:      Simulatore and Tutor
#   - EXECUTABLES such as:              test_tutor and test_simulatore
#
# Specifies the minimum version of CMake required for the project.
# We opted to use version 3.1 unlike what was written in the course slides which used version 2.8.4 because
# the command "set(CMAKE_CXX_STANDARD 11)" was introduced only from version 3.1.
cmake_minimum_required(VERSION 3.10)

# Define the project name
project(HighwayTutor)

# As required by specifications, set the C++11 standard and add the optimization flag "-O3" which allows optimizing
# the code for speed and efficiency, reducing execution times
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS "-O3 -march=native")

# -- DIRECTORY MANAGEMENT
# We include the 'include' and 'src' folders in the compiler's search path. This is fundamental because it allows writing
# #include "Highway.h" without having to specify the relative path (e.g. "../include/Highway.h"). In .cpp files these lines
# of code might appear underlined by the editor, but they are not a problem if compiled with the following CMake.
include_directories(include)
include_directories(src)

# --- LIBRARY DEFINITIONS ---
# Manage libraries that have no direct dependencies with other code files in the project
add_library(highway include/Highway.h src/Highway.cpp)          # Highway library
add_library(randomsim include/RandomSim.h src/RandomSim.cpp)    # RandomSim library
add_library(multa include/Multa.h src/Multa.cpp)                # Multa library

# --- DEFINITIONS AND DEPENDENCIES BETWEEN LIBRARIES ---
# Manage DEPENDENT libraries, i.e., those for Simulatore.cpp and Tutor.cpp files.
# Create the simulatore library which contains the Simulatore.cpp file and the corresponding header.
# The previously generated highway and randomsim libraries are subsequently linked to this library.
add_library(simulatore include/Simulatore.h src/Simulatore.cpp) 
target_link_libraries(simulatore highway randomsim) 

# Create the tutor library which contains the Tutor.cpp file and the corresponding header.
# The previously generated highway and multa libraries are subsequently linked to this library.
add_library(tutor include/Tutor.h src/Tutor.cpp) 
target_link_libraries(tutor highway multa) 


# --- EXECUTABLE DEFINITIONS ---     
# Generate the two required executables starting from the source code present in the src folder.

# 1) Executable: TUTOR
add_executable(test_tutor src/main_tutor.cpp)
# Link the executable to the tutor library which already contains the 'highway' and 'multa' libraries as written before.
target_link_libraries(test_tutor tutor)

# 2) Executable: SIMULATORE
add_executable(test_simulatore src/main_simulator.cpp)
# Link the executable to the simulatore library which already contains the 'highway' and 'randomsim' libraries as written before.
target_link_libraries(test_simulatore simulatore)