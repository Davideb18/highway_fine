/*
    FILE Highway.h
    Author: Davide Berno

    DESCRIPTION:
    Creation of the header for the "Highway" class which is used to manage the
   creation and implementation of the highway starting from the file named
   'Highway.txt' present in the Data directory as requested. The highway is
   built starting from an origin (set equal to 0km) from which it is then
   developed arranging the gates and the entrance/exit junctions each
   characterized by a distance with respect to the origin.

    INPUT FORMAT:
    The structure of the Highway.txt file is standard and is structured as
   follows: <distance in km> <V|S for Gate or Junction> e.g.: 0 S 2 V ...

    FUNCTIONALITY:
     The Highway code is mainly concerned with:
    1) checking input data according to the constraints present in the
   specification 2) allowing rapid access to saved information by means of
   special functions that work with IDs 3) complete exception management

    NOTES:
    1)  I chose not to manually implement copy and move constructors and
   assignment operators, because all members are standard containers, in this
   case std::vector, which guarantee correct memory management, i.e., deep copy
   and maximum efficiency through move semantics as required by the
   specifications

    2)  For exception management, I chose to create classes for each error that
   is thrown, which receive a specific message for each error in the
   constructor. For this reason, I did not proceed with overriding the what()
   method because the message is automatically passed to the base class
   (std::logic_error or std::runtime_error) which handles everything. The goal
   is mainly the possibility of printing dynamic messages containing parameters
   within them that better describe the error allowing its faster correction
*/

#ifndef HIGHWAY_H
#define HIGHWAY_H

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>


namespace sistema_tutor {

/*
CLASS HighwayElement
Every line present in the Highway.txt file corresponds to a node managed through
this class. Each node can be of 2 types:
- V which corresponds to the gate, as well as the tutor detection point
- S which corresponds to the junction which can be an entrance or an exit
*/
class HighwayElement {
public:
  // CONSTRUCTORS
  // -- default constructor --
  HighwayElement() = default;

  // -- constructor with parameters --
  // used to generate objects that will then be contained inside the highway
  // vector inside the constructor the ID is initially initialized to 1, it will
  // be subsequently modified initialization to 1 is purely arbitrary because it
  // will be immediately modified, it could also be set equal to 0 but logically
  // it would have conflicted with one of the requirements even if it would not
  // have generated any error precisely because of the modification that is made
  // later
  HighwayElement(char tipo, int dis);

  // -- METHODS TO RETURN ATTRIBUTES OF THE HighwayElement OBJECT --
  // allow access to data in READ ONLY mode
  int getID() const { return id; }
  char getTipo() const { return tipo; }
  int getDistanza() const { return dis; }

  // -- METHODS TO RETURN ATTRIBUTES OF THE HighwayElement OBJECT --
  // throw exceptions when passed data does not respect requested constraints
  void setID(int id);
  void setTipo(int tipo);
  void setDistanza(int dis);

  // ERROR MANAGEMENT specific for HighwayElement
  // inherited from std::logic_error as they represent errors in the logic of
  // passed parameters ERROR in id parameter format (if < 0)
  class ErroreFormatoID : public std::logic_error {
  public:
    ErroreFormatoID(const std::string &message) : std::logic_error(message) {}
  };

  // ERROR in node type (if neither V nor S)
  class ErroreTipo : public std::logic_error {
  public:
    ErroreTipo(const std::string &message) : std::logic_error(message) {}
  };

  // ERROR if passed distance is negative
  class ErroreDistanzaNegativa : public std::logic_error {
  public:
    ErroreDistanzaNegativa(const std::string &message)
        : std::logic_error(message) {}
  };

private:
  // object specific attributes
  int id;    // progressive index differing between Gates and Junctions
  char tipo; // type 'S' for Junction and 'V' for Gate
  int dis;   // distance from origin (expressed in km)
};

// COMPARISON OPERATORS
// necessary in the sorting process based on distance
bool operator>(const HighwayElement &, const HighwayElement &);
bool operator<(const HighwayElement &, const HighwayElement &);
bool operator==(const HighwayElement &, const HighwayElement &);

/*
    CLASS Highway
    Manages the entire highway structure.
    Deals with reading the 'Highway.txt' file, creating HighwayElement objects,
   sorting them via the sort method and verifying that the highway structure
   complies with project specifications
*/
class Highway {
public:
  // -- EXPLICIT CONSTRUCTOR --
  // used to avoid implicit conversions from string to Highway object.
  // Throws exceptions if the file does not exist or is not structured
  // correctly.
  explicit Highway(const std::string &filename);

  // returns the number of gates present on the highway
  int numVarchi() const;

  // returns the number of junctions present on the highway
  int numSvincoli() const;

  // returns the distance (in km) of the Junction with a certain ID with respect
  // to the origin. throws an exception if there is an error in passing the ID
  // parameter
  int getDistanzaSvincolo(int id) const;

  // returns the distance (in km) of the Gate with a certain ID with respect to
  // the origin. throws an exception if there is an error in passing the ID
  // parameter
  int getDistanzaVarco(int id) const;

  // Prints the sorted list of elements to video
  // implemented as a control method for reading the file
  void stampaAutostrada() const;

  // ERROR MANAGEMENT
  // -- RUNTIME Errors -- depend on external factors (e.g. errors related to
  // imported file) inherited from std::runtime_error
  class ErroreFile : public std::runtime_error {
  public:
    explicit ErroreFile(const std::string &msg) : std::runtime_error(msg) {}
  };

  // ERROR if imported file contains no data
  class ErroreAutostradaVuota : public std::runtime_error {
  public:
    explicit ErroreAutostradaVuota(const std::string &msg)
        : std::runtime_error(msg) {}
  };

  // -- LOGIC Errors -- violate project specifications
  // inherited from std::logic_error
  // ERROR: there are less than 2 gates
  class ErroreNumeroVarchi : public std::logic_error {
  public:
    ErroreNumeroVarchi(const std::string &message)
        : std::logic_error(message) {}
  };

  // ERROR: there is a gate before the first junction or after the last junction
  class ErrorePosizioneVarchi : public std::logic_error {
  public:
    ErrorePosizioneVarchi(const std::string &message)
        : std::logic_error(message) {}
  };

  // ERROR: the distance between a junction and the next gate is less than the
  // minimum distance defined in specifications
  class ErroreDistanzaMinima : public std::logic_error {
  public:
    ErroreDistanzaMinima(const std::string &message)
        : std::logic_error(message) {}
  };

  // ERROR: the passed ID is less than 1 or greater than the total number of
  // Gates/Junctions
  class ErroreID : public std::logic_error {
  public:
    ErroreID(const std::string &message) : std::logic_error(message) {}
  };

private:
  // definition of constants defined in project specifications
  static constexpr int MIN_VARCHI = 2;
  static constexpr int MIN_DISTANZA = 1;

  // main vector containing all elements sorted by distance from origin
  std::vector<HighwayElement> autostrada;

  // these vectors allow quickly finding the position of an element in the
  // 'autostrada' vector given its ID. e.g.: indexVarco[0] contains the index in
  // the 'autostrada' vector where the Gate with ID 1 is located. this allows
  // O(1) access instead of searching linearly in the main vector. the same
  // thing works for Junction
  std::vector<int> indexVarco;
  std::vector<int> indexSvincolo;
};
} // namespace sistema_tutor

#endif // HIGHWAY_H