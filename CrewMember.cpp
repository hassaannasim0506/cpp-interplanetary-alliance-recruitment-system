#include "CrewMember.hpp"

using namespace std;

// base constructor – stores common member fields
CrewMember::CrewMember(string first, string last, float score, int aptitude, int id)
    : firstName(first), lastName(last), TrainingScore(score), MissionAptitude(aptitude), ID(id) {}

// virtual destructor (empty but needed for polymorphism)
CrewMember::~CrewMember() {}

// getters for basic fields
string CrewMember::getFirstName() const { return firstName; }
string CrewMember::getLastName() const { return lastName; }
float CrewMember::getTrainingScore() const { return TrainingScore; }
int CrewMember::getMissionAptitude() const { return MissionAptitude; }
int CrewMember::getID() const { return ID; }

// operator<< calls virtual print() – allows polymorphic output
ostream& operator<<(ostream& os, const CrewMember& member) {
    member.print(os);
    return os;
}
