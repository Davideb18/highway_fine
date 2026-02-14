/*
    FILE: Highway.cpp
    Author: Davide Berno

    Implementation of the Highway class.
*/

#include "Highway.h"
#include <fstream>
#include <string>

namespace sistema_tutor {

Highway::Highway(const std::string &filename) {
  std::ifstream file(filename);

  // Check if the file was opened successfully
  if (!file.is_open()) {
    throw ErroreFile("Impossible to open file: " + filename);
  }

  int dis;
  char tipo;

  // -- START READING --
  // Read data present in 'Highway.txt' and create corresponding HighwayElement
  // objects which are currently ordered based on reading. They will then be
  // loaded into the highway vector where they will be sorted later
  while (file >> dis >> tipo) {
    HighwayElement elemento(tipo, dis);
    autostrada.push_back(elemento);
  }
  file.close(); // Close the file just read
  // -- END READING --

  // Check if the vector is empty before sorting, otherwise throw the
  // corresponding exception
  if (autostrada.empty())
    throw ErroreAutostradaVuota("The highway file is empty!!!");

  // -- VECTOR SORTING
  // Call the sort method which uses the < comparison operator defined at the
  // end of the file, this will allow later to guarantee O(1) access even though
  // highway elements are not sorted in the file, as per specifications
  std::sort(autostrada.begin(), autostrada.end());

  // -- ID ASSIGNMENT --
  // Assign progressive IDs as elements are now sorted and...
  // ...fill the two vectors: indexVarco and indexSvincolo with the
  // corresponding previously sorted elements
  int cont_s = 1;
  int cont_v = 1;
  for (size_t i = 0; i < autostrada.size(); i++) {
    if (autostrada[i].getTipo() == 'V') {
      autostrada[i].setID(cont_v);
      indexVarco.push_back(i);
      cont_v++;
    } else {
      autostrada[i].setID(cont_s);
      indexSvincolo.push_back(i);
      cont_s++;
    }
  }

  // -- CHECKS according to specifications --
  // Each check is then programmed to automatically throw an exception with the
  // error specification 1) Less than two gates
  if (indexVarco.size() < MIN_VARCHI)
    throw ErroreNumeroVarchi("Insufficient gates!!!\n"
                             " FOUND: " +
                             std::to_string(indexVarco.size()) +
                             "\n"
                             " MINIMUM REQUIRED: " +
                             std::to_string(MIN_VARCHI));

  // 2) Gate before the 1st junction or after the last junction.
  if (autostrada.front().getTipo() == 'V' || autostrada.back().getTipo() == 'V')
    throw ErrorePosizioneVarchi("A gate is present before the first junction "
                                "or after the last junction");

  // 3) Minimum distance junction - gate
  for (size_t i = 0; i < autostrada.size() - 1; i++) {
    if (autostrada[i].getTipo() != autostrada[i + 1].getTipo()) {
      if (autostrada[i + 1].getDistanza() - autostrada[i].getDistanza() <
          MIN_DISTANZA) {
        throw ErroreDistanzaMinima("Distance between junction and next gate is "
                                   "less than allowed limit!!!");
      }
    }
  }
}

// Supplementary method used for debugging during design phase
void Highway::stampaAutostrada() const {
  for (size_t i = 0; i < autostrada.size(); i++) {
    if (autostrada[i].getTipo() == 'S')
      std::cout << "Junction ";
    else
      std::cout << "Gate ";
    std::cout << autostrada[i].getID()
              << ":\tkm = " << autostrada[i].getDistanza() << std::endl;
  }
}

// -- GETTER METHODS --
// Returns the number of gates
int Highway::numVarchi() const { return indexVarco.size(); }

// Returns the number of junctions
int Highway::numSvincoli() const { return indexSvincolo.size(); }

// Returns the distance of the junction (can throw an exception based on the
// passed id)
int Highway::getDistanzaSvincolo(int id) const {
  if (id < 1 || id > (int)indexSvincolo.size())
    throw ErroreID("Invalid requested ID!!!" + std::to_string(id));
  return autostrada[indexSvincolo[id - 1]].getDistanza();
}

// Returns the distance of the gate (can throw an exception based on the passed
// id)
int Highway::getDistanzaVarco(int id) const {
  if (id < 1 || id > (int)indexVarco.size())
    throw ErroreID("Invalid requested ID!!!" + std::to_string(id));
  return autostrada[indexVarco[id - 1]].getDistanza();
}

// -- CONSTRUCTOR of the HighwayElement object
// Set the id to 1 which will be modified later and the other parameters based
// on input values These parameters are automatically checked via set methods
HighwayElement::HighwayElement(char tipo, int dis) {
  setID(1);
  setTipo(tipo);
  setDistanza(dis);
}

// -- SETTER METHODS --
// Designed to throw an exception, accompanied by specification, in case the
// passed data is incorrect Set the id for the specific element
void HighwayElement::setID(int id) {
  if (id < 0)
    throw ErroreFormatoID("Attempt to set negative ID: " + std::to_string(id));
  this->id = id;
}

// Set the type of the object to: V or S (lowercase is also accepted)
void HighwayElement::setTipo(int tipo) {
  if (tipo == 'V' || tipo == 'v')
    this->tipo = 'V';
  else if (tipo == 'S' || tipo == 's')
    this->tipo = 'S';
  else
    throw ErroreTipo("File reading error: \n Found invalid type character '" +
                     std::string(1, char(tipo)) +
                     "'!!! \n EXPECTED 'V' or 'S'!!!");
}

// Set the distance relative to the object's origin
void HighwayElement::setDistanza(int dis) {
  if (dis < 0)
    throw ErroreDistanzaNegativa("Attempt to set a negative distance (" +
                                 std::to_string(dis) + " km)!!!");
  this->dis = dis;
}

// -- COMPARISON OPERATORS --
// Overloading of the greater than operator based on the distance of two
// HighwayElement objects
bool operator>(const HighwayElement &h1, const HighwayElement &h2) {
  if (h1.getDistanza() > h2.getDistanza())
    return true;
  return false;
}

// Overloading of the less than operator based on the distance of two
// HighwayElement objects
bool operator<(const HighwayElement &h1, const HighwayElement &h2) {
  if (h1.getDistanza() < h2.getDistanza())
    return true;
  return false;
}

// Overloading of the equality operator based on the distance of two
// HighwayElement objects
bool operator==(const HighwayElement &h1, const HighwayElement &h2) {
  if (h1.getDistanza() == h2.getDistanza())
    return true;
  return false;
}
} // namespace sistema_tutor