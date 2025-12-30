#include "Human.hpp"
#include <iostream>

using namespace std;

// constructor – passes shared fields to CrewMember, sets homeSector
Human::Human(string first, string last, float score, int aptitude, int id, string sector)
    : CrewMember(first, last, score, aptitude, id), homeSector(sector) {}

// getter – returns human's home sector
string Human::getHomeSector() const { 
    return homeSector; 
}

// formatted print for Human entries
void Human::print(ostream& os) const {
    os << "Human Recr.  ID: " << ID << ", " << lastName << ", " << firstName << endl;
    os << "        Aptitude: " << MissionAptitude << ", Score: " << TrainingScore << endl;
    os << "        Home Sector: " << homeSector;
}
