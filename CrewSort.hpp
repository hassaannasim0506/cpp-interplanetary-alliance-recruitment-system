#ifndef CREWSORT_HPP
#define CREWSORT_HPP

#include "CrewMember.hpp"
#include <vector>

// comparator function pointer type – used in bubbleSort
typedef bool (*CrewComparator)(const CrewMember*, const CrewMember*);

// bubble sort that sorts by chosen comparator
std::vector<CrewMember*> bubbleSort(std::vector<CrewMember*> vec, CrewComparator compareFunc);

// simple comparators for single-field sorts
bool compareTrainingScore(const CrewMember* a, const CrewMember* b);
bool compareMissionAptitude(const CrewMember* a, const CrewMember* b);
bool compareFirstName(const CrewMember* a, const CrewMember* b);
bool compareLastName(const CrewMember* a, const CrewMember* b);

// multi-field comparators for more advanced sorting
bool compareMultiHuman(const CrewMember* a, const CrewMember* b);
bool compareMultiAlien(const CrewMember* a, const CrewMember* b);

#endif
