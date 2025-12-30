#ifndef HUMAN_HPP
#define HUMAN_HPP

#include "CrewMember.hpp"
#include <string>

// Human class extends CrewMember
class Human : public CrewMember {
private:
    std::string homeSector;  // human-specific: sector name

public:
    // constructor – includes sector
    Human(std::string first, std::string last, float score, int aptitude, int id, std::string sector);

    // getter for human sector
    std::string getHomeSector() const;

    // print full human info
    void print(std::ostream& os) const override;
};

#endif
