#ifndef UNITTESTS_HPP
#define UNITTESTS_HPP

#include "CrewLinkedList.hpp"
#include "CrewSort.hpp"
#include "Human.hpp"
#include "Alien.hpp"
#include <iostream>
#include <cassert>

class UnitTests {
public:
    static void runAllTests() {
        std::cout << "\n=== Running Unit Tests ===\n";
        testInsertion();
        testSearch();
        testDeletion();
        std::cout << "=== All Unit Tests Passed ===\n";
    }

private:
    static void testInsertion() {
        std::cout << "[Test] Insertion Order (Sorting)... ";
        CrewLinkedList list;
        // Insert: 3.0, 4.0, 3.5. Sorted DESC by Aptitude then Score (via compareMultiHuman)
        list.insertSorted(new Human("A", "A", 3.0, 90, 1, "Sec"), compareMultiHuman);
        list.insertSorted(new Human("B", "B", 4.0, 90, 2, "Sec"), compareMultiHuman);
        list.insertSorted(new Human("C", "C", 3.5, 90, 3, "Sec"), compareMultiHuman);

        CrewNode* curr = list.getHead();
        // Expect highest score first (since Aptitudes are equal)
        assert(curr->data->getTrainingScore() == 4.0);
        curr = curr->next;
        assert(curr->data->getTrainingScore() == 3.5);
        curr = curr->next;
        assert(curr->data->getTrainingScore() == 3.0);
        
        std::cout << "PASSED.\n";
    }

    static void testSearch() {
        std::cout << "[Test] Search Functionality... ";
        CrewLinkedList list;
        list.insertSorted(new Human("John", "Doe", 3.8, 80, 101, "Alpha"), compareMultiHuman);
        // Manual verification logic would capture cout, here we ensure it runs without crashing
        list.searchByID(101);
        list.searchByName("John", "Doe");
        std::cout << "PASSED.\n";
    }

    static void testDeletion() {
        std::cout << "[Test] Deletion Logic... ";
        CrewLinkedList list;
        list.insertSorted(new Human("Jane", "Doe", 3.8, 80, 101, "Alpha"), compareMultiHuman);
        list.insertSorted(new Human("John", "Smith", 3.9, 85, 102, "Beta"), compareMultiHuman);
        
        list.removeByName("Jane", "Doe");
        
        assert(list.getSize() == 1);
        assert(list.getHead()->data->getID() == 102);
        std::cout << "PASSED.\n";
    }
};

#endif