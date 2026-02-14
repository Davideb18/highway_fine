/*
    FILE: main_tutor.cpp
    Author: Davide Berno

    Creation of the executable to test the TUTOR system
    The code limits itself, after creating the highway object and the tutor
   object, to invoking the tutor.run() function which handles automatically all
   the logic and outputs of the tutor file. Exceptions are handled automatically
   at the end of the code by printing the error passed as a message this is
   because every exception (std::runtime_error and std::logic_error) derives
   from the std::exception class which is intercepted here
*/

#include "Highway.h"
#include "Tutor.h"
#include <exception>
#include <iostream>

int main() {
  // Optimization for faster I/O operations
  std::ios::sync_with_stdio(false);
  std::cin.tie(NULL);

  std::cout << "---- SISTEMA TUTOR ----" << std::endl;

  // these are the file paths that will be used, I did it for code clarity and
  // order
  const std::string fileAutostrada = "../Data/Highway.txt";
  const std::string filePassaggi = "../Data/Passages.txt";

  try {
    // create the Highway object passing the highway file which will then be
    // used by the tutor to manage the logic in reference to the various gates
    // and their distance, fundamental for calculating speeds and fines
    sistema_tutor::Highway autostrada(fileAutostrada);
    std::cout << "Map loaded successfully !!";

    // start the tutor passing as parameters the highway object created before
    // and the Passages.txt file which was generated before by the simulator. If
    // the Passages file were not present, the Tutor constructor throws an
    // exception which is handled later
    sistema_tutor::Tutor tutor(autostrada, filePassaggi);

    // print to output the list of commands that can be executed with their
    // brief explanation
    std::cout << std::endl << " COMMAND LIST: " << std::endl;
    std::cout << " > stats             : Show statistics of transit vehicles "
                 "and number of fines"
              << std::endl;
    std::cout << " > set_time <t>      : Advance by <t> SECONDS" << std::endl;
    std::cout << " > set_time <t>m     : Advance by <t> MINUTES" << std::endl;
    std::cout << " > reset             : Completely reset tutor data"
              << std::endl;
    std::cout << std::endl << "Insert command: ";

    // start the tutor which automatically executes the logic and interaction
    // with the user
    tutor.run();
  }

  // EXCEPTION HANDLING
  // this command allows us to handle all exceptions deriving from
  // std::exception printing for each one the error passed through the e.what()
  // command return 1 for a factor of logic correctness as if the flow enters
  // the catch it is because there is an error and it is therefore correct to
  // return a value different from 0
  catch (const std::exception &e) {
    std::cerr << "\n!!! ERROR !!!" << std::endl;
    std::cerr << "Detail:   " << e.what()
              << std::endl; // Print the specific message set in the .cpp
    return 1;
  }
  return 0;
}
