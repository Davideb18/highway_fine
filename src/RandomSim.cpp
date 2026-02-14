/*
    FILE RandomSim.cpp
    Author: Davide Berno

    Implementation of RandomSim.h functions
*/

#include "RandomSim.h"

#include <stdexcept>

namespace sistema_tutor {
/*
    Constructor:
        1. Uses std::random_device to generate a non-deterministic seed for the
   Mersenne Twister generator;
        2. Configures distributions with project constants (as per
   specifications).
*/
RandomSim::RandomSim()
    : gen{std::random_device{}()},
      distLettTar{std::uniform_int_distribution<>(A, Z)},
      distNumTar{std::uniform_int_distribution<>(MIN_TARGA, MAX_TARGA)},
      distIstPart{std::uniform_real_distribution<>(DELTA_MIN_PARTENZA,
                                                   DELTA_MAX_PARTENZA)},
      distVelProf{std::uniform_int_distribution<>(MIN_VELOCITA, MAX_VELOCITA)},
      distTempProf{std::uniform_int_distribution<>(MIN_TEMPO, MAX_TEMPO)} {}

/*
    Function for generating an integer number in the range [min - max] (values
   provided as parameters). A new distribution is declared in the function,
   according to the requested interval.

    The function also verifies the validity of the interval. If min > max, a
   "std::invalid_argument" exception is thrown with a descriptive message.
*/
int RandomSim::genInt(int min, int max) {
  if (min > max)
    throw std::invalid_argument(
        "Error! Minimum value is greater than maximum!");

  std::uniform_int_distribution<int> dist(min, max);
  return dist(gen);
}

/*
    Function for generating a real number in the range [min - max] (values
   provided as parameters). A new distribution is declared in the function,
   according to the requested interval.

    The function also verifies the validity of the interval. If min > max, a
   "std::invalid_argument" exception is thrown with a descriptive message.
*/
double RandomSim::genDouble(double min, double max) {
  if (min > max)
    throw std::invalid_argument(
        "Error! Minimum value is greater than maximum!");

  std::uniform_real_distribution<double> dist(min, max);
  return dist(gen);
}

/*
    Function for plate generation. The functions "genLettTarga()" and
   "genNumTarga()" are used in generation.
*/
std::string RandomSim::genTarga() {
  std::string str;
  // Optimization with preemptive allocation of necessary capacity to
  // contain the entire plate
  str.reserve(DIM_TARGA);

  // Plate generation (2 letters - 3 numbers - 2 letters)
  // 1. Generation of the first 2 letters
  str += genLettTarga();
  str += genLettTarga();

  // 2. Generation of the 3 numbers
  int numTarga = genNumTarga();
  if (numTarga < 100)
    str += '0';
  if (numTarga < 10)
    str += '0';
  str += std::to_string(numTarga);

  // 3. Generation of the last 2 letters
  str += genLettTarga();
  str += genLettTarga();

  return str;
}

/*
    Function for generating the plate number
*/
int RandomSim::genNumTarga() { return distNumTar(gen); }

/*
    Function for generating the plate letters
*/
char RandomSim::genLettTarga() { return static_cast<char>(distLettTar(gen)); }

/*
    Function for generating the departure instant
*/
double RandomSim::genIstPart() { return distIstPart(gen); }

/*
    Function for generating the profile speed
*/
int RandomSim::genVelProfilo() { return distVelProf(gen); }

/*
    Function for generating the profile time
*/
int RandomSim::genTempProfilo() { return distTempProf(gen); }
} // namespace sistema_tutor
