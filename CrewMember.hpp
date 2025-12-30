#ifndef CREWMEMBER_HPP
#define CREWMEMBER_HPP

#include <string>
#include <iostream>

// base class for both Human and Alien crew
class CrewMember {
protected:
    std::string firstName;      // common: first name
    std::string lastName;       // common: last name
    float TrainingScore;        // common: training score
    int MissionAptitude;        // common: aptitude score
    int ID;                     // unique ID number

public:
    // constructor for shared fields
    CrewMember(std::string first, std::string last, float score, int aptitude, int id);

    // virtual destructor for polymorphic cleanup
    virtual ~CrewMember();

    // getters for basic info
    std::string getFirstName() const;
    std::string getLastName() const;
    float getTrainingScore() const;
    int getMissionAptitude() const;
    int getID() const;

    // virtual print function for derived classes to override
    virtual void print(std::ostream& os) const = 0;
};

// stream operator uses virtual print()
std::ostream& operator<<(std::ostream& os, const CrewMember& member);

#endif
