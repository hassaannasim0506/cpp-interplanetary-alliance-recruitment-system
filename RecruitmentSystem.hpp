#ifndef RECRUITMENT_SYSTEM_HPP
#define RECRUITMENT_SYSTEM_HPP

#include <vector>
#include "CrewLinkedList.hpp"
#include "CrewMember.hpp"

// Load data from text files into the two linked lists
void loadData(CrewLinkedList& humans, CrewLinkedList& aliens);

// Merge human and alien lists into a single vector, preserving ordering rules
std::vector<CrewMember*> mergeLists(const CrewLinkedList& humans, const CrewLinkedList& aliens);

// Search interface (ID or Name) used by the main menu
void performSearch(const CrewLinkedList& humans, const CrewLinkedList& aliens);

// Innovation feature: print demographic counts
void printInnovationReport(const CrewLinkedList& humans, const CrewLinkedList& aliens);

// single field sort (training score, aptitude, first name, last name) - from pahse 1 
void displaySingleFieldSort(const CrewLinkedList& humans, const CrewLinkedList& aliens);

//  From phase 1 - overall multi field sort
void displayOverallSort(const CrewLinkedList& humans, const CrewLinkedList& aliens);

#endif
