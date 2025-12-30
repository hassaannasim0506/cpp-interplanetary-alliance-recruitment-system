#include "CrewSort.hpp"
#include "Human.hpp"
#include "Alien.hpp"
#include <utility>

using namespace std;

// bubble sort
vector<CrewMember*> bubbleSort(vector<CrewMember*> vec, CrewComparator compareFunc) {
    int n = vec.size();
    bool swapped;

    for (int i = 0; i < n - 1; i++) {
        swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            // if comparator says "next comes before current", swap them
            if (compareFunc(vec[j + 1], vec[j])) {
                swap(vec[j], vec[j + 1]);
                swapped = true;
            }
        }
        // if no swaps in this pass, array is sorted
        if (!swapped) break;
    }
    return vec;
}

// simple comparators for sorting by one field
bool compareTrainingScore(const CrewMember* a, const CrewMember* b) {
    return a->getTrainingScore() > b->getTrainingScore();  // higher first
}

bool compareMissionAptitude(const CrewMember* a, const CrewMember* b) {
    return a->getMissionAptitude() > b->getMissionAptitude();  // higher first
}

bool compareFirstName(const CrewMember* a, const CrewMember* b) {
    return a->getFirstName() < b->getFirstName();  // alphabetical
}

bool compareLastName(const CrewMember* a, const CrewMember* b) {
    return a->getLastName() < b->getLastName();  // alphabetical
}

// multi-sort for humans – aptitude score  sector
bool compareMultiHuman(const CrewMember* a, const CrewMember* b) {
    const Human* humanA = static_cast<const Human*>(a);
    const Human* humanB = static_cast<const Human*>(b);

    // compare primary field
    if (a->getMissionAptitude() != b->getMissionAptitude())
        return a->getMissionAptitude() > b->getMissionAptitude();

    // secondary field
    if (a->getTrainingScore() != b->getTrainingScore())
        return a->getTrainingScore() > b->getTrainingScore();

    // tertiary – alphabetical by sector
    return humanA->getHomeSector() < humanB->getHomeSector();
}

// multi-sort for aliens – aptitude , score , homeworld
bool compareMultiAlien(const CrewMember* a, const CrewMember* b) {
    const Alien* alienA = static_cast<const Alien*>(a);
    const Alien* alienB = static_cast<const Alien*>(b);

    if (a->getMissionAptitude() != b->getMissionAptitude())
        return a->getMissionAptitude() > b->getMissionAptitude();

    if (a->getTrainingScore() != b->getTrainingScore())
        return a->getTrainingScore() > b->getTrainingScore();

    // alphabetical by planet
    return alienA->getHomeworld() < alienB->getHomeworld();
}
