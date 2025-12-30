#include "Alien.hpp"
#include <iostream>

using namespace std;

// constructor – forwards common fields to CrewMember, sets homeworld + linkTest
Alien::Alien(string first, string last, float score, int aptitude, int id, string world, TelepathicLinkTest test)
    : CrewMember(first, last, score, aptitude, id), homeworld(world), linkTest(test) {}

// returns homeworld string
string Alien::getHomeworld() const { 
    return homeworld; 
}

// returns reference to link test object
const TelepathicLinkTest& Alien::getLinkTest() const { 
    return linkTest; 
}

// formatted print for Alien entries
void Alien::print(ostream& os) const {
    os << "Alien Recr.  ID: " << ID << ", " << lastName << ", " << firstName << endl;
    os << "        Aptitude: " << MissionAptitude << ", Score: " << TrainingScore << endl;
    os << "        Homeworld: " << homeworld << endl;
    linkTest.print(os);  // print telepathic test stats
}
