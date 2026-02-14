/*
    FILE RandomSim.h
    Author: Davide Berno

    To make the realization and management of the "Simulator" class more
   immediate, it was decided to move the generation of random values external to
   the class. This "RandomSim" class was therefore designed which, alongside
   generic methods for generating numbers within the range passed via
   parameters, presents a whole series of other methods specifically designed
   for the generation of simulator vehicles. To make the generations, it was
   decided to use the "random" library and in particular a pseudorandom number
   generator based on the Mersenne Twister algorithm. To maximize code
   optimization, it was chosen to make the distributions members of the class
   (only distributions for generations in constant ranges). This ensures that
   resource allocation occurs only once (at class instantiation), making
   generation methods extremely light and fast.
*/

#ifndef RANDOMSIM_H
#define RANDOMSIM_H

#include <random>
#include <string>

namespace sistema_tutor {
class RandomSim {
private:
  // Private constants for default values
  // Constants related to the plate
  static constexpr int DIM_TARGA = 7;   // Number of plate characters
  static constexpr char A = 'A';        // Letter 'A'
  static constexpr char Z = 'Z';        // Letter 'Z'
  static constexpr int MIN_TARGA = 0;   // Minimum numeric value
  static constexpr int MAX_TARGA = 999; // Maximum numeric value
  // Constants related to departure instant
  static constexpr double DELTA_MIN_PARTENZA = 0.5;  // Minimum delta value
  static constexpr double DELTA_MAX_PARTENZA = 10.0; // Maximum delta value
  // Constants related to speed profile
  static constexpr int MIN_VELOCITA = 80;  // Minimum speed value
  static constexpr int MAX_VELOCITA = 190; // Maximum speed value
  static constexpr int MIN_TEMPO = 5;      // Minimum time value
  static constexpr int MAX_TEMPO = 15;     // Maximum time value

  // Pseudorandom number generator based on Mersenne Twister algorithm
  std::mt19937 gen;

  // Definition of distributions for generating parameters in specific intervals
  std::uniform_int_distribution<int>
      distLettTar; // Distribution for generating a plate letter
  std::uniform_int_distribution<int>
      distNumTar; // Distribution for generating the plate number
  std::uniform_real_distribution<double>
      distIstPart; // Distribution for generating the departure instant
  std::uniform_int_distribution<int>
      distVelProf; // Distribution for generating profile speed
  std::uniform_int_distribution<int>
      distTempProf; // Distribution for generating profile time

  // Helper functions for "genTarga()" function
  char genLettTarga(); // Generation of plate letters [A - Z]
  int genNumTarga();   // Generation of plate number [0 - 999]
public:
  // Default constructor
  RandomSim();

  // Copy and move are disabled to ensure generator integrity and avoid improper
  // class use Elimination of copy constructor and copy assignment
  RandomSim(const RandomSim &) = delete;
  RandomSim &operator=(const RandomSim &) = delete;
  // Elimination of move constructor and move assignment
  RandomSim(RandomSim &&) = delete;
  RandomSim &operator=(RandomSim &&) = delete;
  // Automatic destructor
  ~RandomSim() = default;

  // "General" functions
  // Function deputed to generating integers in range [min - max]
  int genInt(int min, int max);
  // Function deputed to generating real numbers in range [min - max]
  double genDouble(double min, double max);

  // Function deputed to generating Vehicle plate
  std::string genTarga();
  // Function deputed to generating Vehicle departure instant (as per
  // specifications)
  double genIstPart();
  // Functions deputed to generating Vehicle speed profile
  int genVelProfilo();  // Speed generation (as per specifications)
  int genTempProfilo(); // Time interval generation (as per specifications)
};
} // namespace sistema_tutor

#endif // RANDOMSIM_H
