#include "RecruitmentSystem.hpp"
#include "UnitTests.hpp"
#include "Human.hpp"
#include "Alien.hpp"
#include "TelepathicLinkTest.hpp"
#include "CrewSort.hpp"
#include <iostream>
#include <limits>
#include <cstdlib>

using namespace std;

// safe input that keeps asking until a valid value is provided
template <typename T>
void safeInput(T& var) {
    while (true) {
        cin >> var;
        if (!cin.fail()) {
            return;
        }
        cout << "Invalid input. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// helper to add a new human or alien recruit and insert into sorted list
void addNewRecruit(CrewLinkedList& humans, CrewLinkedList& aliens) {
    int type;
    cout << "Add recruit type (1 = Human, 2 = Alien): ";
    safeInput(type);

    if (type == 1) {
        string f, l, sector;
        float score;
        int aptitude;

        cout << "First name: ";
        cin >> ws >> f;
        cout << "Last name: ";
        cin >> ws >> l;
        cout << "Home Sector: ";
        cin >> ws >> sector;

        cout << "Training Score: ";
        safeInput(score);

        cout << "Mission Aptitude: ";
        safeInput(aptitude);

        int newID = 30000000 + rand();

        humans.insertSorted(
            new Human(f, l, score, aptitude, newID, sector),
            compareMultiHuman
        );

        cout << "Human recruit added.\n";
    } else if (type == 2) {
        string f, l, world;
        float score;
        int aptitude;
        int ss, cl, eo, cr;

        cout << "First name: ";
        cin >> ws >> f;
        cout << "Last name: ";
        cin >> ws >> l;
        cout << "Homeworld: ";
        cin >> ws >> world;

        cout << "Training Score: ";
        safeInput(score);

        cout << "Mission Aptitude: ";
        safeInput(aptitude);

        cout << "Signal Strength (0-10): ";
        safeInput(ss);
        cout << "Cognitive Link (0-10): ";
        safeInput(cl);
        cout << "Empathic Overlay (0-10): ";
        safeInput(eo);
        cout << "Cognitive Resistance (0-10): ";
        safeInput(cr);

        TelepathicLinkTest test(ss, cl, eo, cr);

        int newID = 40000000 + rand();

        aliens.insertSorted(
            new Alien(f, l, score, aptitude, newID, world, test),
            compareMultiAlien
        );

        cout << "Alien recruit added.\n";
    } else {
        cout << "Invalid recruit type selection.\n";
    }
}

int main() {
    CrewLinkedList humans;
    CrewLinkedList aliens;

    loadData(humans, aliens);

    int choice = -1;
    while (choice != 0) {
        cout << "\n=============================================\n";
        cout << "Interplanetary Alliance Recruitment System\n";
        cout << "=============================================\n";
        cout << "1. Display Humans (linked list order)\n";
        cout << "2. Display Aliens (linked list order)\n";
        cout << "3. Search Recruits\n";
        cout << "4. Delete Recruit by Name\n";
        cout << "5. MERGE and Display Qualified\n";
        cout << "6. Add New Recruit\n";
        cout << "7. Phase 1: Single field sort view\n";
        cout << "8. Phase 1: Overall multi field sort view\n";
        cout << "9. Innovation: Demographics Report\n";
        cout << "10. Run Unit Tests\n";
        cout << "0. Exit\n";
        cout << "Enter selection: ";

        safeInput(choice);

        switch (choice) {
            case 1:
                humans.print("Human Recruits");
                break;

            case 2:
                aliens.print("Alien Recruits");
                break;

            case 3:
                performSearch(humans, aliens);
                break;

            case 4: {
                string f, l;
                cout << "Enter First Name: ";
                cin >> ws >> f;
                cout << "Enter Last Name: ";
                cin >> ws >> l;
                humans.removeByName(f, l);
                aliens.removeByName(f, l);
                cout << "Deletion complete if found.\n";
                break;
            }

            case 5: {
                vector<CrewMember*> merged = mergeLists(humans, aliens);
                cout << "\n--- Merged Qualified Crew ---\n";
                for (auto* m : merged) {
                    Alien* alienPtr = dynamic_cast<Alien*>(m);
                    if (alienPtr) {
                        if (alienPtr->getLinkTest().getTotal() >= 15) {
                            cout << *m << "\n\n";
                        }
                    } else {
                        cout << *m << "\n\n";
                    }
                }
                break;
            }

            case 6:
                addNewRecruit(humans, aliens);
                break;

            case 7:
                displaySingleFieldSort(humans, aliens);
                break;

            case 8:
                displayOverallSort(humans, aliens);
                break;

            case 9:
                printInnovationReport(humans, aliens);
                break;

            case 10:
                UnitTests::runAllTests();
                break;

            case 0:
                cout << "Exiting.\n";
                break;

            default:
                cout << "Invalid choice. Please pick between 0 and 10.\n";
        }
    }

    return 0;
}
