#ifndef ALIEN_HPP
#define ALIEN_HPP

#include "CrewMember.hpp"
#include "TelepathicLinkTest.hpp"
#include <string>

// Alien class extends CrewMember
class Alien : public CrewMember {
private:
    std::string homeworld;         // alien-specific: planet name
    TelepathicLinkTest linkTest;   // telepathic test results (object)

public:
    // constructor – includes homeworld + link test
    Alien(std::string first, std::string last, float score, int aptitude, int id, std::string world, TelepathicLinkTest test);

    // getters
    std::string getHomeworld() const;                     // alien homeworld
    const TelepathicLinkTest& getLinkTest() const;        // telepathic test object

    // print full alien info
    void print(std::ostream& os) const override;
};

#endif
