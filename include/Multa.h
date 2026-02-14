/*
    FILE Multa.h
    Author: Davide Berno

    Definition of the "Multa" (Fine) class.
    This class has the task of containing data related to a speeding violation
    detected by the Tutor system.

    A Multa type object is instantiated when the Tutor detects that the average
   speed of a vehicle between two consecutive gates exceeds the allowed limit
   which is set to 130km/h. The object contains the details of the single fined
   vehicle.

        We opted to generate a separate class instead of directly implementing
   the print function inside the tutor file (as was the initial idea) because,
   with a view to publishing the project, we thought it might be convenient to
   provide the implementer with the possibility to quickly modify the output
   format without modifying the logic of the tutor system, thus maintaining a
   separation between the heart of the controller and the data representation.
*/

#ifndef MULTA_H
#define MULTA_H

#include <iostream>
#include <string>

namespace sistema_tutor {
class Multa {
public:
  // -- CONSTRUCTOR --
  /* Initializes the fine object containing all vehicle details such as:
     1) targa: i.e., the string identifying the vehicle.
2) varcoInizio and varcoFine: are the IDs of the gates between which the
violation occurred 3) velocitaMedia: i.e., the average speed in the section 4)
tInizio and tFine: passage instants at the respective gates (in seconds).
*/
  Multa(std::string targa, int varcoInizio, int varcoFine, double velocitaMedia,
        double tInizio, double tFine);

  // PRINT FUNCTION
  // Prints the fine data to output allowing its easy formatting according to
  // different specifications defined as const as it does not modify the object
  void stampaMulta() const;

private:
  // ATTRIBUTES of the fine object
  // Plate
  std::string targa;

  // START GATE of the zone traveled with average speed over the allowed limit
  int varcoInizio;

  // EXIT GATE of the zone traveled with average speed over the allowed limit
  int varcoFine;

  // AVERAGE SPEED DETECTED in the section, i.e., the speed that caused the fine
  double velocitaMedia;

  // ENTRY INSTANT in the gate 'varcoInizio'
  double tInizio;

  // ENTRY INSTANT in the gate 'varcoFine'
  double tFine;
};

} // namespace sistema_tutor

#endif
