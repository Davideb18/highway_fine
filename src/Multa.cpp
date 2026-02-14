/*
    FILE Multa.cpp
    Author: Davide Berno

    Implementation of the 'Multa' (Fine) class
*/

#include "Multa.h"

namespace sistema_tutor {
// -- CONSTRUCTOR --
// FORMAL NOTE: I used the initialization list to initialize fields directly
// because it turns out to be more efficient compared to a normal assignment
// (this->targa = targa)
Multa::Multa(std::string targa, int varcoInizio, int varcoFine,
             double velocitaMedia, double tInizio, double tFine)
    : targa(targa), varcoInizio(varcoInizio), varcoFine(varcoFine),
      velocitaMedia(velocitaMedia), tInizio(tInizio), tFine(tFine) {}

// Method to print the fine
// At this point, thanks to the encapsulation technique we adopted, it will be
// possible to add specific methods to export data in the desired format like
// JSON or others without affecting the code that manages the detection logic
void Multa::stampaMulta() const {

  std::cout << "----------------  FINE  ----------------" << std::endl
            << "PLATE:" << targa << std::endl
            << "SECTION: from gate " << varcoInizio << " to gate " << varcoFine
            << std::endl
            << "AVERAGE SPEED: " << velocitaMedia << "km/h" << std::endl
            << "INSTANT I gate: " << tInizio << "s" << std::endl
            << "INSTANT II gate: " << tFine << "s" << std::endl;
  std::cout << "-----------------------------------------" << std::endl;
}

} // namespace sistema_tutor
