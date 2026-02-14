/*
    FILE Tutor.cpp
    Author: Davide Berno

    Implementation of the Tutor class.
*/

#include "Tutor.h"
#include "Multa.h"

#include <fstream>
#include <iostream>

#include <algorithm> // used to call the sort() function
#include <cctype>    //for std::isaplha()

namespace sistema_tutor {
// -- CONSTRUCTOR --
Tutor::Tutor(Highway &hw, const std::string &passagesPath)
    : hwRiferimento(hw), passagesFile(passagesPath) {

  // initialize the transit vector per gate:
  // must already be of size nGATES-1, all initialized to 0
  // to be able to increment transits for each gate by 1 at each passage
  for (int i = 0; i < hwRiferimento.numVarchi(); i++) {
    transitiPerVarco.push_back(0);
  }

  // as soon as the object is created, loading of passages starts immediately by
  // reading the file passed as a parameter
  caricaPassaggi();

  // sort them by increasing time
  sortPassaggi();
}

// -- run() METHOD --
void Tutor::run() {
  std::string comando;
  std::string argomento;

  while (std::cin >> comando) {

    // SET TIME
    if (comando == "set_time") {
      // ATTENTION:
      // handle the case where the argument is missing because
      // otherwise it would remain equal to the previous one
      if (!(std::cin >> argomento)) {
        argomento = "";
        // reset cin to continue writing
        std::cin.clear();
      }

      setTime(argomento);
    }

    // RESET
    else if (comando == "reset") {
      reset();
    }

    // STATS
    else if (comando == "stats") {
      stats();
    }

    // OTHER
    else {
      std::cout << "Invalid command" << std::endl;
    }
  }
}

// SET TIME command
void Tutor::setTime(std::string &arg) {
  double deltaT = 0.0;

  EsitoSetTime esito = analizzaSetTime(arg, deltaT);

  if (esito != EsitoSetTime::Valido) {
    switch (esito) {
    case EsitoSetTime::ArgomentoMancante:
      std::cout << "Error set_time: missing argument" << std::endl;
      break;
    case EsitoSetTime::NumeroNonValido:
      std::cout << "Error set_time: invalid number" << std::endl;
      break;
    case EsitoSetTime::SuffissoNonValido:
      std::cout << "Error set_time: invalid suffix" << std::endl;
      break;
    case EsitoSetTime::ValoreNegativo:
      std::cout << "Error set_time: negative value" << std::endl;
      break;
    default:
      std::cout << "Error set_time" << std::endl;
    }
    return;
  }

  avanzaFinoA(tempo + deltaT);

  // Check if we have finished data
  if (cursore >= passaggi.size()) {
    std::cout << std::endl;
    std::cout << "!!! WARNING !!!" << std::endl;
    std::cout << "All available passages have been analyzed" << std::endl;
    std::cout << "Simulation finished" << std::endl;
  }
}

// STATS command
void Tutor::stats() {
  std::cout << "----------  STATISTICS  -----------" << "\n\n";

  for (std::size_t i = 0; i < transitiPerVarco.size(); i++) {
    double mediaMinuto =
        (tempo != 0.0) ? (transitiPerVarco[i] / (tempo / 60.0)) : 0.0;

    std::cout << "GATE: " << (i + 1) << "\n"
              << "number of vehicles = " << transitiPerVarco[i]
              << "    average per minute = " << mediaMinuto << "\n"
              << "\n";
  }

  double velocitaMedia = (sommaTempiSec != 0.0)
                             ? (sommaDistanzeKm / (sommaTempiSec / 3600.0))
                             : 0.0;

  std::cout << "\n"
            << "\n"
            << "AVERAGE TRAFFIC SPEED = " << velocitaMedia << "km/h"
            << "\n";

  std::cout << "NUMBER OF FINED VEHICLES: " << targheMultate.size() << "\n";
  std::cout << "-----------------------------------" << std::endl;
}

// RESET command
void Tutor::reset() {
  // reset everything
  cursore = 0;
  tempo = 0.0;

  ultimoPerTarga.clear();
  targheMultate.clear();

  for (std::size_t i = 0; i < transitiPerVarco.size(); i++) {
    transitiPerVarco[i] = 0;
  }

  sommaDistanzeKm = 0.0;
  sommaTempiSec = 0.0;

  std::cout << "--------  TUTOR RESET  --------" << std::endl;
}

// -- gestisciPassaggio() METHOD --
void Tutor::gestisciPassaggio(Passaggio &p) {

  // 1.update car count per gate
  transitiPerVarco[p.varcoID - 1]++;

  // 2.check if car passed another gate
  auto &ultimo = ultimoPerTarga[p.targa];

  // if it's not the first gate it passes
  if (ultimo.valido) {
    // calculate speed
    double d1 = hwRiferimento.getDistanzaVarco(ultimo.varcoID);
    double d2 = hwRiferimento.getDistanzaVarco(p.varcoID);

    double distanzaKm = (d2 - d1);
    double deltaTSec = p.t - ultimo.t;

    double velocita = (deltaTSec != 0 && distanzaKm != 0)
                          ? (distanzaKm / (deltaTSec / 3600.0))
                          : 0.0;

    // for calculating average speed stats
    sommaDistanzeKm += distanzaKm;
    sommaTempiSec += deltaTSec;

    // if there is an infringement and the plate does not belong to the set of
    // fined plates
    if (velocita > 130 && targheMultate.count(p.targa) == 0) {

      targheMultate.insert(p.targa); // the plate will not be fined again

      // create a fine and print it
      Multa m(p.targa, ultimo.varcoID, p.varcoID, velocita, ultimo.t, p.t);
      m.stampaMulta();
    }
  }
  // in any case, update ultimoVarco
  ultimo.varcoID = p.varcoID;
  ultimo.t = p.t;
  ultimo.valido = true;
}

// -- analizzaSetTime() METHOD
Tutor::EsitoSetTime Tutor::analizzaSetTime(std::string &arg, double &deltaT) {

  // empty string case
  if (arg == "")
    return EsitoSetTime::ArgomentoMancante;

  // std::string::back() returns a direct reference to the last character of a
  // string extract the last character (suffix)
  char suffisso = arg.back();

  // check: if suffix is an 'm', check = true; if instead
  // suffix is another letter, it's not good, so check = false.
  // check remains false even if there is no suffix, which means
  // we are staying in seconds.
  bool controllo = false;

  // std::isalpha() checks if the given character is an alphabet or not
  // I need it to exclude the case where we stay in seconds, i.e. when
  // the last character extracted with arg.back() is a number.
  if (std::isalpha(suffisso)) {
    if (suffisso == 'm')
      controllo = true;
    else
      return EsitoSetTime::SuffissoNonValido;
  }

  // extract the number
  std::string s = (controllo) ? (arg.substr(0, arg.size() - 1)) : (arg);

  // variable to save the number in minutes or seconds
  double valore = 0.0;

  // if stod throws invalid argument (e.g. input = 'set_time 20abm'),
  // then result will be invalid number
  try {
    // std::stod string to double, throws InvalidArgument (and out of range)
    valore = std::stod(s);
  } catch (const std::invalid_argument &) {
    return EsitoSetTime::NumeroNonValido;
  }

  // negative value case
  if (valore < 0.0)
    return EsitoSetTime::ValoreNegativo;

  // if everything is fine
  deltaT = (controllo) ? (valore * 60.0) : valore;
  return EsitoSetTime::Valido;
}

// -- avanzaFinoA() METHOD --
void Tutor::avanzaFinoA(double newTime) {
  while (cursore < passaggi.size() && passaggi[cursore].t <= newTime) {
    gestisciPassaggio(passaggi[cursore]);
    cursore++;
  }

  tempo = newTime;
}

// -- caricaPassaggi() METHOD --
void Tutor::caricaPassaggi() {
  std::ifstream file(passagesFile);

  // if file doesn't open throw an exception that will be handled in main
  if (!file.is_open()) {
    throw Highway::ErroreFile(
        "\nERROR OPENING A FILE.\n"
        "Check that:\n"
        "1. The file 'Highway.txt' exists !!\n"
        "2. The file '" +
        passagesFile +
        "' exists !!\n"
        "If the latter is not present, you must verify the simulator file "
        "with the command ./main_simulator");
  }

  int id;
  std::string targa;
  double tempo;

  // read from file in order id - plate - time and insert them as attributes
  // of various Passaggio objects and insert this object into the vector
  // passaggi to mark all passages from Passages.txt file

  // Optimization: Reserve estimated memory to avoid reallocations
  // Assuming average 3 passages per vehicle for 1M vehicles = 3M
  passaggi.reserve(3000000);

  while (file >> id >> targa >> tempo) {

    Passaggio p;
    p.varcoID = id;
    p.targa = targa;
    p.t = tempo;

    passaggi.push_back(p);
  }

  file.close();
}

// sort passages vector, calling sort function, according to value of variable t
void Tutor::sortPassaggi() {
  std::sort(passaggi.begin(), passaggi.end(),
            [](const Passaggio &a, const Passaggio &b) { return a.t < b.t; });
}

} // namespace sistema_tutor
