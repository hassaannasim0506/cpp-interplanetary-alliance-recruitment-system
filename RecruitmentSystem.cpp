#include "RecruitmentSystem.hpp"
#include "Human.hpp"
#include "Alien.hpp"
#include "CrewSort.hpp"
#include "TelepathicLinkTest.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>
#include <stdexcept>

using namespace std;

// helper to update label and count vectors for the innovation report
static void updateStats(const string& key, vector<string>& keys, vector<int>& counts) {
    for (size_t i = 0; i < keys.size(); i++) {
        if (keys[i] == key) {
            counts[i]++;
            return;
        }
    }
    keys.push_back(key);
    counts.push_back(1);
}

void loadData(CrewLinkedList& humans, CrewLinkedList& aliens) {
    long long currentID = 25220000;
    string line;

    // Load Humans
    ifstream humanFile("human-crew.txt");
    if (humanFile.is_open()) {
        getline(humanFile, line); // skip header

        int lineNum = 1;
        while (getline(humanFile, line)) {
            lineNum++;
            stringstream ss(line);
            try {
                string first, last, sector;
                float score;
                int aptitude;

                if (!(ss >> first >> last >> sector >> score >> aptitude)) {
                    throw runtime_error("Incomplete record");
                }

                if (sector == "Bata") {
                    cout << "Warning: Typo 'Bata' corrected to 'Beta' on line " << lineNum << ".\n";
                    sector = "Beta";
                }

                if (sector != "Alpha" && sector != "Beta" && sector != "Gamma" &&
                    sector != "Delta" && sector != "Zeta" && sector != "Omega" && sector != "Sigma") {
                    throw runtime_error("Unknown Sector: " + sector);
                }

                if (score < 0.0f || score > 5.0f || aptitude < 0 || aptitude > 100) {
                    throw runtime_error("Values out of range");
                }

                humans.insertSorted(
                    new Human(first, last, score, aptitude, static_cast<int>(currentID++), sector),
                    compareMultiHuman
                );

            } catch (const exception& e) {
                cout << "Error line " << lineNum << " (Humans): " << e.what() << endl;
            }
        }
        humanFile.close();
    }

    // Load Aliens
    ifstream alienFile("alien-crew.txt");
    if (alienFile.is_open()) {
        getline(alienFile, line); // skip header

        int lineNum = 1;
        while (getline(alienFile, line)) {
            lineNum++;
            stringstream ss(line);
            try {
                string first, last, world;
                float score;
                int aptitude, ss_val, cl_val, eo_val, cr_val;

                if (!(ss >> first >> last >> world >> score >> aptitude
                      >> ss_val >> cl_val >> eo_val >> cr_val)) {
                    throw runtime_error("Incomplete record");
                }

                if (score < 0.0f || score > 5.0f || aptitude < 0 || aptitude > 100) {
                    throw runtime_error("Values out of range");
                }

                TelepathicLinkTest test(ss_val, cl_val, eo_val, cr_val);
                aliens.insertSorted(
                    new Alien(first, last, score, aptitude, static_cast<int>(currentID++), world, test),
                    compareMultiAlien
                );

            } catch (const exception& e) {
                cout << "Error line " << lineNum << " (Aliens): " << e.what() << endl;
            }
        }
        alienFile.close();
    }
}

// Merge Humans and Aliens
vector<CrewMember*> mergeLists(const CrewLinkedList& humans, const CrewLinkedList& aliens) {
    vector<CrewMember*> merged;
    CrewNode* h = humans.getHead();
    CrewNode* a = aliens.getHead();

    while (h != nullptr && a != nullptr) {
        if (h->data->getMissionAptitude() > a->data->getMissionAptitude()) {
            merged.push_back(h->data);
            h = h->next;
        } else if (a->data->getMissionAptitude() > h->data->getMissionAptitude()) {
            merged.push_back(a->data);
            a = a->next;
        } else {
            // equal aptitude: compare training score, human first on tie
            if (h->data->getTrainingScore() >= a->data->getTrainingScore()) {
                merged.push_back(h->data);
                h = h->next;
            } else {
                merged.push_back(a->data);
                a = a->next;
            }
        }
    }

    while (h) {
        merged.push_back(h->data);
        h = h->next;
    }
    while (a) {
        merged.push_back(a->data);
        a = a->next;
    }

    return merged;
}

void performSearch(const CrewLinkedList& humans, const CrewLinkedList& aliens) {
    int choice;
    cout << "Search by: 1. ID, 2. Name: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid search option.\n";
        return;
    }

    if (choice == 1) {
        int id;
        cout << "Enter ID: ";
        cin >> id;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid ID.\n";
            return;
        }
        cout << "--- Human Results ---\n";
        humans.searchByID(id);
        cout << "--- Alien Results ---\n";
        aliens.searchByID(id);
    } else if (choice == 2) {
        string f, l;
        cout << "Enter First Name: ";
        cin >> f;
        cout << "Enter Last Name: ";
        cin >> l;
        cout << "--- Human Results ---\n";
        humans.searchByName(f, l);
        cout << "--- Alien Results ---\n";
        aliens.searchByName(f, l);
    } else {
        cout << "Invalid search option.\n";
    }
}

void printInnovationReport(const CrewLinkedList& humans, const CrewLinkedList& aliens) {
    cout << "\n=== INNOVATION: DEMOGRAPHICS REPORT ===\n";
    vector<string> labels;
    vector<int> counts;

    CrewNode* curr = humans.getHead();
    while (curr) {
        Human* h = dynamic_cast<Human*>(curr->data);
        if (h) {
            updateStats(h->getHomeSector(), labels, counts);
        }
        curr = curr->next;
    }

    curr = aliens.getHead();
    while (curr) {
        Alien* a = dynamic_cast<Alien*>(curr->data);
        if (a) {
            updateStats(a->getHomeworld(), labels, counts);
        }
        curr = curr->next;
    }

    for (size_t i = 0; i < labels.size(); i++) {
        cout << labels[i] << ": " << counts[i] << " recruits\n";
    }
    cout << "=======================================\n";
}

// convert a linked list into a vector of CrewMember pointers
static vector<CrewMember*> listToVector(const CrewLinkedList& list) {
    vector<CrewMember*> vec;
    CrewNode* curr = list.getHead();
    while (curr) {
        vec.push_back(curr->data);
        curr = curr->next;
    }
    return vec;
}

// Phase 1 style single field sort view
void displaySingleFieldSort(const CrewLinkedList& humans, const CrewLinkedList& aliens) {
    int speciesChoice;
    cout << "\nSingle field sort on: 1. Humans, 2. Aliens: ";
    cin >> speciesChoice;

    if (cin.fail() || (speciesChoice != 1 && speciesChoice != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid selection for category.\n";
        return;
    }

    cout << "Sort by:\n";
    cout << "  1. Training score (high to low)\n";
    cout << "  2. Mission aptitude (high to low)\n";
    cout << "  3. First name (A to Z)\n";
    cout << "  4. Last name (A to Z)\n";
    cout << "Enter choice: ";

    int fieldChoice;
    cin >> fieldChoice;

    if (cin.fail() || fieldChoice < 1 || fieldChoice > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid field selection.\n";
        return;
    }

    const CrewLinkedList& list = (speciesChoice == 1) ? humans : aliens;
    vector<CrewMember*> data = listToVector(list);

    CrewComparator cmp = nullptr;
    switch (fieldChoice) {
        case 1: cmp = compareTrainingScore; break;
        case 2: cmp = compareMissionAptitude; break;
        case 3: cmp = compareFirstName; break;
        case 4: cmp = compareLastName; break;
        default: break;
    }

    if (!cmp) {
        cout << "Comparator not set.\n";
        return;
    }

    vector<CrewMember*> sorted = bubbleSort(data, cmp);

    cout << "\n--- Single field sorted view ---\n";
    for (CrewMember* m : sorted) {
        if (m) {
            cout << *m << "\n\n";
        }
    }
}

// Phase 1 style overall multi field sort view
void displayOverallSort(const CrewLinkedList& humans, const CrewLinkedList& aliens) {
    int speciesChoice;
    cout << "\nOverall multi field sort on: 1. Humans, 2. Aliens: ";
    cin >> speciesChoice;

    if (cin.fail() || (speciesChoice != 1 && speciesChoice != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid selection for category.\n";
        return;
    }

    vector<CrewMember*> data;

    if (speciesChoice == 1) {
        // For Humans -  all entries, sorted by compareMultiHuman
        data = listToVector(humans);
        data = bubbleSort(data, compareMultiHuman);
        cout << "\n--- Overall multi field sort: Humans ---\n";
    } else {
        // For aliens - filter out unqualified, then sort by compareMultiAlien
        CrewNode* curr = aliens.getHead();
        while (curr) {
            Alien* a = dynamic_cast<Alien*>(curr->data);
            if (!a || a->getLinkTest().getTotal() >= 15) {
                data.push_back(curr->data);
            }
            curr = curr->next;
        }
        data = bubbleSort(data, compareMultiAlien);
        cout << "\n--- Overall multi field sort: Aliens (qualified only) ---\n";
    }

    for (CrewMember* m : data) {
        if (m) {
            cout << *m << "\n\n";
        }
    }
}
