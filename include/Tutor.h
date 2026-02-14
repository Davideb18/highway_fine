/*
    FILE Tutor.h
    Author: Davide Berno

    Definition of the Tutor class.
*/
#ifndef TUTOR_H
#define TUTOR_H

#include <string>
#include <vector>

// The tutor works with plates, each car appears multiple times at different
// moments and in unpredictable order, so I can't use vector. Need a structure
// that manages plate (key) and information about the last passage (value).
#include <unordered_map>

// If a car passes through two gates and the average speed is above 130,
// it must be fined. But if the same thing happens between the second and third
// gate we must not fine the car again. To avoid duplicates, a set is used.
#include <unordered_set>

#include "Highway.h" // in include folder

namespace sistema_tutor {
class Tutor {

public:
  // CONSTRUCTOR:
  // constructor that receives the highway hw by reference
  // and the path for the Passages.txt file
  Tutor(Highway &hw, const std::string &passagesPath);
  // Disable default constructor because a highway is needed
  // for tutor functioning
  Tutor() = delete;

  /*
   * IMPORTANT:
   * I do not implement destructor/copy constructors/move because
   * the default ones are fine. Moreover, using std data structures
   * such as unordered_map, unordered_set and vector, such operations
   * are handled automatically by them.
   * Finally, I emphasize that copying or moving a Tutor is not
   * necessary given that it should be an object created only once.
   */

  /*
   * IMPORTANT:
   * The idea is to have only the object creation in main and then call
   * the run() function without having to "touch" tutor object elements in main.
   * In this way I avoid violating encapsulation principles.
   * For example, if I have to do "reset" in main, I would empty the tutor data
   * structures from outside and that is not good.
   */
  void run();

private:
  // CONSTRUCTOR PARAMETERS:
  Highway &hwRiferimento;   // hw object reference (name to be reviewed)
  std::string passagesFile; // file path

  // ENUM ESITOSETTIME:
  // In the 'analizzaSetTime()' function I wanted to create
  // "specialized" outputs for every possible user oversight.
  // EsitoSetTime represents ONE possible result, for this reason
  // I use an enumeration.
  enum class EsitoSetTime {
    Valido,
    ArgomentoMancante,
    NumeroNonValido,
    SuffissoNonValido,
    ValoreNegativo
  };

  // STRUCT PASSAGGIO:
  // I need it as a container for a row of the Passages file
  // "<#gate> <plate> <instant>"
  struct Passaggio {
    int varcoID;       // Gate ID (1...N)
    std::string targa; // plate
    double t;          // seconds
  };

  // STRUCT ULTIMOVARCO:
  // Represents the last gate the vehicle passed through
  // and the moment it passed.
  // Needed to calculate the average between two consecutive gates.
  // ATTENTION: 'bool valido' serves to determine if the
  // average is actually calculable. Clearly the vehicle
  // must have passed through two gates for the average to be
  // calculable, if this is true then valido = true.
  struct UltimoVarco {
    int varcoID;         // Gate ID (1...N)
    double t;            // seconds
    bool valido = false; // false if it's the vehicle's first passage
  };

  // FILE LOGIC:

  // Save all passages from Passages.txt file inside
  // a vector to then be able to access them.
  std::vector<Passaggio> passaggi;
  // use size_t because it is standard for STL data structures. The
  // convenience (but also riskiness) lies in being an
  // unsigned int.
  std::size_t cursore = 0;

  // TIME ADVANCEMENT LOGIC:
  // in setTime input I receive the time increase, i.e. the
  // deltaT. I need a variable that allows advancing
  // in time.
  double tempo = 0.0;

  // DATA STRUCTURES:
  // MAP
  // map key plate, value UltimoVarco
  std::unordered_map<std::string, UltimoVarco> ultimoPerTarga;
  // SET
  // set of fined plates
  std::unordered_set<std::string> targheMultate;

  // vector for stats command.
  // Each vector index corresponds to Gate ID (-1).
  // Inside the vector I simply have a counter of
  // passages for each gate.
  // ATTENTION: since the vector will not be filled in
  // linear manner (a vehicle could pass first
  // through Gate 4 rather than Gate 1), I will have to
  // manually fill each index with '0'.
  std::vector<int> transitiPerVarco;

  // AVERAGE SPEED CALCULATION:
  /*
   * ATTENTION:
   * To calculate the overall average speed I cannot use
   * simply 'sum of speeds'/'number of vehicles',
   * because vehicles travel sections in different times,
   * so I have to do the weighted average of speeds
   * (where weights are times). The correct formula obtained
   * from calculation via weighted average is:
   * average speed = sumDistancesKm/(sumTimesSec/3600) -> km/h
   */
  double sommaDistanzeKm = 0.0; // tot km traveled in sections
  double sommaTempiSec = 0.0;   // tot sec elapsed in sections

  // FILE READING:
  // Reads Passages file and loads each Passaggio into the
  // passaggi vector.
  // Throws 'ErroreFile()' from highway.
  void caricaPassaggi();

  // PASSAGES SORT:
  // reorders passages.
  void sortPassaggi(); // I must have passages in increasing time order

  // COMMANDS
  void setTime(std::string &arg); // by reference I avoid useless copies
  void reset();
  void stats();

  // INPUT STRING READING:
  // When I receive setTime command, I must verify possible
  // invalid arguments. In this regard, for each invalid
  // argument I return one of the possible 'errors'
  // present in the ENUM.
  // (arg not const reference because I use arg.substr())
  EsitoSetTime analizzaSetTime(std::string &arg, double &deltaT);

  // VOID AVANZAFINOA:
  // advances time up to newTime handling all passages
  // with instant less than-equal to newTime.
  void avanzaFinoA(double newTime);

  // VOID GESTISCIPASSAGGIO:
  // When a passage arrives:
  // 1) update gate count (for stats command)
  // 2) verify that the plate has not passed through only one
  //    gate (with bool valido), if not:
  //		- calculate distance
  //		- calculate time
  //		- average speed
  //		- fine
  // 3) update UltimoVarco
  void gestisciPassaggio(Passaggio &p);
};

} // namespace sistema_tutor

#endif
