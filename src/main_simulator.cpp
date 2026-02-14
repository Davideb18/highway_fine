/*
    FILE: main_simulator.cpp
    Author: Davide Berno
    ID: 2140111

    Creation of the executable for the SIMULATOR.
    The code limits itself to creating the highway object which will then be
   used in the simulatore.cpp file. The latter is invoked via the command
    sim.generaSimulazione() which guarantees the production of the two files
    'Passages.txt' and 'Run.txt' carried out automatically inside
    Simulatore.cpp. Exceptions are handled at the end of the code by printing
    to output the error passed as a message. This is because every
    exception (std::runtime_error and std::logic_error) derives from the
    std::exception class which is intercepted here.
*/

#include <exception>
#include <iostream>

#include "Highway.h"
#include "Simulatore.h"
int main() {
  // Optimization for faster I/O operations
  std::ios::sync_with_stdio(false);

  // Define file names
  // It was decided to use "const string" instead of "define" to allow
  // keeping the type explicit and checking scope correctness
  const std::string fileAutostrada = "../Data/Highway.txt";

  // "sim" (namespace: sistema_tutor) is used to avoid ambiguity with namespace
  // std
  using namespace sistema_tutor;

  try {
    // Highway is initialized, "Highway.txt" file is read
    Highway autostrada(fileAutostrada);

    // Simulator is initialized, associated with the newly created highway
    Simulatore sim(autostrada);

    // Simulation starts
    std::cout << "Starting simulation..." << std::endl;
    sim.generaSimulazione();

    std::cout << "Simulation completed successfully." << std::endl;
    std::cout
        << "Files 'Runs.txt' and 'Passages.txt' have been generated in the "
           "Data folder."
        << std::endl;
  } catch (Highway::ErroreFile &e) {
    std::cerr << e.what() << std::endl;
    return -1;
  } catch (sistema_tutor::HighwayElement::ErroreFormatoID &e) {
    std::cerr << e.what() << std::endl;
    return -2;
  } catch (Highway::ErroreID &e) {
    std::cerr << e.what() << std::endl;
    return -3;
  } catch (Veicolo::ErroreTempoNonValido &e) {
    std::cerr << e.what() << std::endl;
    return -4;
  } catch (Veicolo::ErroreSvincoliNonValidi &e) {
    std::cerr << e.what() << std::endl;
    return -5;
  } catch (Simulatore::ErroreFile &e) {
    std::cerr << e.what() << std::endl;
    return -6;
  }

  return 0;
}
