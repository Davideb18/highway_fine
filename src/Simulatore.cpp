/*
    FILE Simulatore.cpp
    Author: Davide Berno

    Implementation of Simulatore and Veicolo classes.

*/

#include "Simulatore.h"

#include <fstream>
#include <unordered_set>
#include <utility> // Included for usage of move

namespace sistema_tutor {
/*
    Constructor with Veicolo parameters: receives plate, entrance ramp,
   departure instant and speed profile vector. Exceptions handled:
        1. Invalid ramp IDs (IDs must be numbers greater than 1);
        2. Entrance ramp ID greater than exit ramp ID;
        3. Negative departure instant.
*/
Veicolo::Veicolo(std::string targa, int svincoloIn, int svincoloUsc,
                 double part, std::vector<ProfiloVelocita> prof)
    : targa(std::move(targa)), svincoloIn(svincoloIn), svincoloUsc(svincoloUsc),
      part(part), prof(std::move(prof)) {
  if (svincoloIn < MIN_ID_SVINCOLO || svincoloUsc < MIN_ID_SVINCOLO)
    throw Highway::ErroreID(
        "Errore: veicolo creato con uno svincolo non valido!");
  if (svincoloIn >= svincoloUsc)
    throw ErroreSvincoliNonValidi();
  if (part < NULL_TEMP)
    throw ErroreTempoNonValido();
}

/*
    Default constructor of Simulatore: initializes the Simulatore, associating
   it with the highway provided as parameter on whose basis the simulation will
   be carried out.

    The constructor also pre-allocates the memory necessary to contain
   NUM_VEICOLI. It was chosen to use "reserve()" instead of initializing the
   vector with the size (e.g. "veicoli(NUM_VEICOLI)") because, in the latter
   case, NUM_VEICOLI "empty" vehicles would be constructed via the default
   constructor (not present). Reserve instead pre-allocates simply the memory.
   This allows, in "generazioneVeicoli()", to construct Veicolo objects directly
   in the final memory with "emplace_back(...)", thus avoiding "double"
   operations.
*/
Simulatore::Simulatore(const Highway &h) : autostrada(h) {
  veicoli.reserve(NUM_VEICOLI);
}

/*
    Function for generating NUM_VEICOLI vehicles, refer to comments in
   implementation for individual design choices made.
*/
void Simulatore::generazioneVeicoli() {
  // A set is created to be exploited as a license plate database, useful to
  // ensure uniqueness of generated plates Although the probability of obtaining
  // equal plates is low, this choice avoids the need to handle complex
  // scenarios, such as simultaneous presence of two vehicles with the same
  // plate or generation of trips too close in time ("absurd") for the same
  // vehicle. Given the nature of the project, it was deemed that implementing a
  // logic for handling multiple trips was beyond the main objectives of the
  // simulation, thus preferring a more linear solution.
  std::unordered_set<std::string> databaseTarghe;
  std::string targa;

  const int NUM_SVIN =
      autostrada.numSvincoli(); // Declaration of a constant for preserving the
                                // number of ramps
  double temp =
      0; // Working variable, useful for generation of departure instants

  for (size_t ve = 0; ve < NUM_VEICOLI; ve++) {
    // Plate generation and verification to avoid duplicates, with insertion of
    // the same into the SET.
    do {
      targa = rand.genTarga();
    } while (databaseTarghe.count(
        targa)); // count returns 1 if a match is found, 0 otherwise
    databaseTarghe.insert(targa); // Insert plate into set

    // Generation of entrance ramp
    // Ramp generation is carried out in range [1, NUM_SVIN - 1] to avoid that
    // the generated value corresponds to the ID of the last ramp. In that case,
    // in fact, the vehicle could not exit the highway as there are no
    // subsequent ramps.
    int svincoloIn = rand.genInt(1, NUM_SVIN - 1);

    // Generate exit ramp
    // The exit ramp is generated in range [svincoloIn + 1, NUM_SVIN], i.e. from
    // the ID following the entrance ramp ID to the ID of the last ramp.
    int svincoloUsc = rand.genInt(svincoloIn + 1, NUM_SVIN);

    // Generation of departure instant
    // For generation, the "genIstPart" method is used which provides an
    // interval of seconds, set as per specifications, with respect to the
    // previous vehicle. To keep track of progress I use the "temp" variable
    // which, starting from 0, is gradually incremented during vehicle
    // generation.
    temp += rand.genIstPart();

    // Generation of speed profile by means of the appropriate method
    std::vector<ProfiloVelocita> profili =
        generatoreProfilo(svincoloIn, svincoloUsc);

    veicoli.emplace_back(std::move(targa), svincoloIn, svincoloUsc, temp,
                         std::move(profili));
    // NOTE: std::move leaves "targa" string in a valid but unspecified state,
    // at next iteration it is overwritten with "targa = rand.genTarga()".
  }
}

/*
    Function for generating speed profile. After receiving, as parameters, the
   ID of entrance and exit ramps and having saved their distance from the
   beginning of the highway, the function generates the speed profile. Synthesis
   of generation:
        1. A speed and a time interval are generated exploiting the appropriate
   "RandomSim" functions;
        2. With generated data, the partial distance reached by the vehicle is
   calculated;
        3. If with the generated profile the vehicle exceeds the exit ramp
   distance, the time interval is recalculated to guarantee reaching the correct
   distance;
        4. These operations are repeated until the ramp is reached.

    For comparisons between double variables, a tolerance has been set (saved in
   TOLLERANZA constant). Refer to implementation for individual design choices
   made.
*/
std::vector<ProfiloVelocita> Simulatore::generatoreProfilo(int svincoloIn,
                                                           int svincoloUsc) {
  // Creation of a vector for saving generated profiles
  std::vector<ProfiloVelocita> profili_generati;
  // dis_pos: Working variable, progressively incremented at profile generation
  // with distances calculated starting from profiles themselves. Varies from
  // entrance ramp distance to exit ramp distance.
  double dis_pos = autostrada.getDistanzaSvincolo(svincoloIn);
  // dis_usc: Reference of vehicle exit from highway.
  double dis_usc = autostrada.getDistanzaSvincolo(svincoloUsc);

  // The while "with tolerance" allows skipping the loop iteration where
  // "dis_pos" is slightly lower than "dis_usc" due to rounding errors (due to
  // inexact representation of decimal numbers) accumulated in operations.
  while (dis_usc - dis_pos > TOLLERANZA) {
    // Proceed to generation of a speed by means of appropriate
    // "genVelProfilo()" function of Random.
    int gen_vel = rand.genVelProfilo();
    // The "genTempProfilo()" function returns an integer value, as per
    // specifications. It was preferred however to use a double variable as,
    // with the last profile, the possibility of obtaining a real value is
    // concrete.
    double gen_temp_min = rand.genTempProfilo();
    double gen_temp_ore =
        minutiAOre(gen_temp_min); // The "gen_temp_min" variable is converted
                                  // from minutes to hours
    double dis = gen_vel * gen_temp_ore; // Calculate distance
    // At this point three cases are possible:
    //  1. dis_pos + dis > dis_usc --> with generated speed and times "dis_usc"
    //  is exceeded, i.e. distance of exit gate.
    //     It is therefore necessary, as per specifications, to calculate the
    //     time necessary to reach "dis_usc" traveling at speed "vel";
    //  2. dis_pos + dis < dis_usc --> generated speed and times are not
    //  sufficient to reach distance "dis_usc", proceed,
    //     to next iteration with generation of a new speed profile;
    //  3. dis_pos + dis == dis_usc --> the vehicle has perfectly reached the
    //  exit ramp, no further calculations are made, except
    //     incrementing "dis_pos" to terminate the loop and saving the profile.
    // The TOLERANCE allows skipping the if if "dis_pos + dis" turns out to be
    // slightly higher than "dis_usc" due to rounding errors (due to inexact
    // representation of decimal numbers) accumulated in operations.
    // Recalculation of time is therefore avoided as it would produce negligible
    // variations compared to the already generated value.
    if (dis_pos + dis > dis_usc + TOLLERANZA) {
      double delta_dis = dis_usc - dis_pos; // Calculate delta between exit ramp
                                            // distance and current position
      gen_temp_ore = delta_dis / gen_vel;   // Calculate time necessary to reach
                                            // exit ramp from current position
      dis = delta_dis;
      gen_temp_min =
          oreAMinuti(gen_temp_ore); // Convert new generated time to minutes
    }
    dis_pos += dis; // Increment traveled distance
    profili_generati.push_back({gen_vel, gen_temp_min});
  }
  return profili_generati; // Compiler will use Copy Elision
}

/*
    Function for generating "Runs.txt" file in path saved in "p_file1" string.
    An exception is thrown in case of file opening problems.
*/
void Simulatore::generaFileRuns() const {
  std::ofstream file(p_file1);

  if (!file.is_open()) {
    throw ErroreFile();
  }

  ProfiloVelocita prof;
  for (size_t ve = 0; ve < NUM_VEICOLI; ve++) {
    file << veicoli[ve].getTarga() << " " << veicoli[ve].getSvincoloIn() << " "
         << veicoli[ve].getSvincoloUsc() << " " << veicoli[ve].getPartenza();
    int prof_size = veicoli[ve].numProf();
    for (size_t index_prof = 0; index_prof < prof_size; index_prof++) {
      prof = veicoli[ve].getProf(index_prof);
      file << " " << prof.vel << " " << prof.temp;
      if (index_prof < prof_size - 1)
        file << ",";
    }
    file << "\n";
  }

  file.close();
}

/*
    Function for calculating passages for gates and for generating
   "Passages.txt" file (path saved in "p_file2" string). Synthesis of function
   operation for each vehicle:
        1. Vehicle data are retrieved, specifically departure instant, entrance
   and exit ramp distance;
        2. For each gate the distance is saved, after verifying actual crossing,
   passage instant is calculated;
        3. Result is saved directly in "Passages.txt" file.

    An exception is thrown in case of file opening problems.
    For comparisons between double variables, a tolerance has been set (saved in
   TOLLERANZA constant). Refer to implementation for individual design choices
   made.
*/
void Simulatore::generaFilePassages() const {
  std::ofstream file(p_file2);

  if (!file.is_open()) {
    throw ErroreFile();
  }

  for (size_t ve = 0; ve < NUM_VEICOLI; ve++) {
    // Vehicle entrance and exit references from highway
    // dis_usc: Vehicle entrance reference into highway.
    double dis_in = autostrada.getDistanzaSvincolo(veicoli[ve].getSvincoloIn());
    // dis_usc: Vehicle exit reference from highway.
    double dis_usc =
        autostrada.getDistanzaSvincolo(veicoli[ve].getSvincoloUsc());

    // Current vehicle state variables
    double dis_pos =
        dis_in; // Variable incremented gradually, to keep track of traveled
                // distance, keeping highway start as reference
    double temp_tot_sec =
        veicoli[ve].getPartenza(); // A variable is initialized for total time
                                   // calculation (managed in seconds)
    double temp_rimanente_ore =
        0; // Variable necessary to save times of profiles not completely
           // traveled (see below) (managed in hours)

    size_t index_prof =
        0; // Variable to scroll speed profiles of vehicle of interest

    // Working variables to save data necessary for simulation (NOTE: declared
    // here for persistence of values in them) Speed profile which will be
    // loaded with vehicle profile of index "index_prof" (initially 0, then
    // incremented)
    ProfiloVelocita p;
    // Some variables useful to preserve vehicle speed and time data for each
    // profile are declared (temp_ore managed in hours)
    int vel;
    double temp_ore;

    // Loop index represents Gate ID, therefore included in range [1, numVarchi]
    for (size_t var = 1; var <= autostrada.numVarchi(); var++) {
      // Gate distance is retrieved
      double dis_varco = autostrada.getDistanzaVarco(var);

      // Check if gate is located before entrance ramp
      // If this condition is verified gate is skipped and next one verified!
      if (dis_varco < dis_in)
        continue;

      // At first gate subsequent to exit ramp loop is terminated.
      if (dis_varco > dis_usc)
        break;

      // Conditions verified, we have certainty that vehicle will actually cross
      // the gate

      // The following loop allows simulating vehicle movement and calculating
      // time necessary for reaching the gate. The while condition "with
      // tolerance", allows stopping simulation when vehicle reaches negligible
      // distance from gate. A further iteration which would result in
      // insignificant calculation for simulation purposes is avoided.
      while (dis_varco - dis_pos > TOLLERANZA) {
        double dis; // Variable useful for distance calculations

        // --- FROM HERE ON TIMES ARE MANAGED IN HOURS ---
        // In "temp_rimanente_ore" track is kept of possible remaining time of
        // last profile used to reach previous gate. Tolerance allows discarding
        // infinitesimal time remainders, guaranteeing that each new iteration
        // works on physically consistent data (NOTE: tolerance, in this case,
        // has been inserted for greater safety. Rest of code in fact, makes it
        // decidedly unlikely to obtain such small values).
        if (temp_rimanente_ore <
            TOLLERANZA) { // In this case, having no times to "consume", I load
                          // directly values from profile
          p = veicoli[ve].getProf(index_prof);
          vel = p.vel; // Speed value is loaded from profile
          temp_ore = minutiAOre(
              p.temp);  // Time value is loaded from profile (p.temp is in
                        // minutes --> perform conversion to hours!)
          index_prof++; // Profile index is incremented for next use
          // [NOTE: Increment of index_prof occurs without limit checks on
          // vector since it is guaranteed that number of profiles is sufficient
          // to cover vehicle path. Since uncrossed gates have already been
          // filtered, a verification on index is unnecessary.]
        } else {
          temp_ore =
              temp_rimanente_ore; // In this case there is time to "consume",
                                  // remainder of time preserved in
          temp_rimanente_ore = 0; // "temp_rimanente_ore" is therefore used.
        }

        dis = vel * temp_ore; // Calculate distance
        // Once dis is calculated, we find ourselves with three possible cases:
        //  1. dis_pos + dis > dis_varco --> with profile speed and time vehicle
        //  exceeds gate, effective time necessary
        //     to reach gate is calculated.
        //  2. dis_pos + dis < dis_varco --> vehicle has not reached gate,
        //  proceed to consider next speed profile.
        //  3. dis_pos + dis == dis_varco --> vehicle has perfectly reached
        //  gate, no further calculations are made, except
        //     incrementing "dis_pos" to terminate loop.
        // This verification is carried out with tolerance which allows skipping
        // if when "dis_pos + dis" is slightly higher than "dis_varco".
        // Recalculation of time is therefore avoided as it would produce
        // negligible variations compared to considered value.
        if (dis_pos + dis > dis_varco + TOLLERANZA) {
          // Difference between gate distance and distance reached with previous
          // profile is calculated
          double delta_dis = dis_varco - dis_pos;
          // distance = speed * time --> time = distance / speed
          double temp_usato = delta_dis / vel;
          // To correctly terminate loop:
          dis = delta_dis;
          // Since condition of if above is verified, there is a time "surplus"
          // of profile that cannot be lost. To reach (potential) next gate
          // vehicle will have to travel at speed "vel" for other "temp_ore -
          // temp_usato" hours
          temp_rimanente_ore = temp_ore - temp_usato;
          temp_ore = temp_usato;
          // --- HERE TIME MANAGEMENT IN HOURS ENDS. SWITCH TO SECONDS AS PER
          // SPECIFICATIONS ---
        }
        // At this point, in all cases explicitly stated previously, it is
        // possible to increment total traveled distance:
        dis_pos += dis;
        temp_tot_sec += oreASecondi(
            temp_ore); // --> remember that "temp_ore" was previously calculated
                       // in hours: conversion to seconds is performed
      }
      // Vehicle has certainly reached gate. Inside "temp_tot_sec" variable is
      // preserved value of interest which is saved to file:
      file << var << " " << veicoli[ve].getTarga() << " " << temp_tot_sec
           << "\n";
    }
  }
  file.close();
}

/*
    Function for generating simulation, calling, in correct order, private
   functions:
        1. generazioneVeicoli() --> generation of Vehicles vector (and speed
   profiles)
        2. generaFileRuns() --> generation of "Runs.txt" file
        3. generaFilePassages() --> calculation of Vehicles passage for gates
   and generation of "Passages.txt" file
*/
void Simulatore::generaSimulazione() {
  // 1. Generation of Vehicles (with relative speed profiles)
  generazioneVeicoli();

  // 2. Writing "Runs.txt" file
  generaFileRuns();

  // 3. Writing "Passages.txt" file
  generaFilePassages();
}

/*
    Function for conversion of hours to seconds
*/
double oreASecondi(double ore) { return ore * 3600.0; }

/*
    Function for conversion of minutes to hours
*/
double minutiAOre(double minuti) { return minuti / 60.0; }

/*
    Function for conversion of hours to minutes
*/
double oreAMinuti(double ore) { return ore * 60.0; }
} // namespace sistema_tutor
