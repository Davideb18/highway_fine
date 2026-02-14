/*
    FILE Simulatore.h
    Author: Davide Berno

    The "Simulatore" class represents the base for generating files necessary
   for the operation of the Tutor system. The class has the task of generating
   vehicles, their motion inside the highway and, finally, calculating data
   relative to their passages at Tutor system gates. What is produced by the
   class is provided to the final user through the generation of two distinct
   text files "Runs.txt" and "Passages.txt", containing respectively information
   and speed profiles of each vehicle, and data relative to passages for Tutor
   gates.

    In coding it was thought to create a class named "Veicolo", containing
   everything necessary to best represent each generated vehicle. This class is
   flanked by a small structure, named "ProfiloVelocita", useful to preserve
   generated data of the speed profile.

    Finally, a class was coded, named "RandomSim", specifically studied for all
   random generations necessary to "Simulatore". The idea of decoupling
   generations from "Simulatore" class was thought to make code cleaner and more
   immediate to read, besides allowing simpler and more efficient management of
   generations themselves. For choices made, please refer to "RandomSim.h" file.

*/

#ifndef SIMULATORE_H
#define SIMULATORE_H

#include "Highway.h"
#include "RandomSim.h"

#include <stdexcept>
#include <string>
#include <vector>

namespace sistema_tutor {
// Structure containing variables necessary to represent speed profile (speed
// and time)
struct ProfiloVelocita {
  int vel;     // Speed is managed in km/h (as per specifications)
  double temp; // Time is managed in minutes (as per specifications)
  // --> NOTE: Specifications require that time interval generation occurs as
  // integer value,
  //           and so "genTempProfilo()" function of "RandomSim" was designed.
  //           Here it was however opted to save time in a double variable as,
  //           in the last speed profile, it is probable to generate a
  //           non-integer time interval (see "Simulatore.cpp" file).
};

// The class represents a highway vehicle. In design phase it was decided to
// keep this class as general as possible. For this reason, the class does not
// verify if provided parameters respect values of ranges required by
// specifications, but limits itself to signaling situations of evident
// illogicality of the vehicle. Generation of data in correct ranges was
// delegated to "Simulatore" and "RandomSim".
class Veicolo {
private:
  // Private constants for default values
  static constexpr int MIN_ID_SVINCOLO = 1; // Minimum valid ID for ramps
  static constexpr double NULL_TEMP = 0.0;  // Null time

  // Private member variables
  std::string targa;                 // Vehicle plate
  int svincoloIn;                    // Entrance ramp ID
  int svincoloUsc;                   // Exit ramp ID
  double part;                       // Departure instant
  std::vector<ProfiloVelocita> prof; // Speed profile

public:
  // Default constructor is not created, the one with parameters is sufficient
  // Constructor with parameters
  Veicolo(std::string targa, int svincoloIn, int svincoloUsc, double part,
          std::vector<ProfiloVelocita> prof);
  // Copy constructor and assignment
  Veicolo(Veicolo const &) = default;
  Veicolo &operator=(Veicolo const &) = default;
  // Move constructor and assignment
  Veicolo(Veicolo &&) = default;
  Veicolo &operator=(Veicolo &&) = default;
  // Destructor
  ~Veicolo() = default;

  // Member functions for accessing vehicle data
  const std::string &getTarga() const {
    return targa;
  } // Function to obtain plate
  int getSvincoloIn() const {
    return svincoloIn;
  } // Function to obtain entrance ramp ID
  int getSvincoloUsc() const {
    return svincoloUsc;
  } // Function to obtain exit ramp ID
  double getPartenza() const {
    return part;
  } // Function to obtain departure instant
  const ProfiloVelocita &getProf(int index) const {
    return prof[index];
  } // Function to obtain speed profile of index "index"
  int numProf() const {
    return prof.size();
  } // Function to obtain number of stored speed profiles

  // Inner classes for exceptions:
  // Exception to throw if provided time is not valid (e.g. negative)
  class ErroreTempoNonValido : public std::logic_error {
  public:
    ErroreTempoNonValido() : std::logic_error("") {}
    const char *what() const noexcept override {
      return "Error: provided time is not valid!";
    }
  };

  // Exception to throw if provided ramps are not valid (e.g. entrance ramp ID >
  // exit ramp ID)
  class ErroreSvincoliNonValidi : public std::logic_error {
  public:
    ErroreSvincoliNonValidi() : std::logic_error("") {}
    const char *what() const noexcept override {
      return "Error: entrance ramp is after exit ramp!";
    }
  };
};

class Simulatore {
private:
  // Private constants for default values
  static constexpr int NUM_VEICOLI = 1000000; // Number of vehicles to generate
  static constexpr int DIM_TARGA = 7;         // Number of plate characters
  static constexpr double TOLLERANZA =
      1e-7; // Tolerance useful for comparisons between doubles

  // Function for generating vehicles
  void generazioneVeicoli();
  // Function for generating "Runs.txt" file
  void generaFileRuns() const;
  // Function for calculating passage instant for gates by vehicles and for
  // generating "Passages.txt" file
  void generaFilePassages() const;
  // Function for generating speed profile of a vehicle
  std::vector<ProfiloVelocita> generatoreProfilo(int svincoloIn,
                                                 int svincoloUsc);

  // Private members
  // Reference to "Highway" object --> it is the highway on which simulation is
  // based (see "Highway.h")
  const Highway &autostrada;
  // Object of type "RandomSim" --> useful for generating random values for
  // vehicles (see "RandomSim.h")
  RandomSim rand;
  // Vector containing vehicles
  std::vector<Veicolo> veicoli;

  // Save addresses of the two text files to produce
  std::string p_file1 = "../Data/Runs.txt";
  std::string p_file2 = "../Data/Passages.txt";

public:
  // Default constructor is not created, the one with parameter is sufficient
  // Constructor with parameter (explicit to avoid unwanted implicit
  // conversions)
  explicit Simulatore(const Highway &h);

  // Implementation chosen for "Simulatore" makes any copy or move operation
  // absolutely useless: on possible copied object one could only call
  // "generaSimulazione()" producing a simulation ex - novo. For this reason it
  // was decided not to make copy and move operations available. ELIMINATION OF
  // COPY CONSTRUCTOR AND ASSIGNMENT
  Simulatore(const Simulatore &) = delete;
  Simulatore &operator=(const Simulatore &) = delete;

  // ELIMINATION OF MOVE CONSTRUCTOR AND ASSIGNMENT
  Simulatore(Simulatore &&) = delete;
  Simulatore &operator=(Simulatore &&) = delete;

  // Destructor
  ~Simulatore() = default;

  // Function for generating simulation
  void generaSimulazione();

  // Inner classes for exceptions:
  // Exception to throw in case of file opening errors.
  class ErroreFile : public std::runtime_error {
  public:
    ErroreFile() : std::runtime_error("") {}
    const char *what() const noexcept override {
      return "Error: impossible to open file!";
    }
  };
};

// Utility functions for time conversions
double oreASecondi(double ore);   // Conversion from hours to seconds
double minutiAOre(double minuti); // Conversion from minutes to hours
double oreAMinuti(double ore);    // Conversion from hours to minutes
} // namespace sistema_tutor

#endif // SIMULATORE_H
