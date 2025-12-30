#ifndef CREWLINKEDLIST_HPP
#define CREWLINKEDLIST_HPP

#include "CrewMember.hpp"
#include <iostream>
#include <string>
#include <cctype>

// Node Class
class CrewNode {
public:
    CrewMember* data;
    CrewNode* next;
    CrewNode(CrewMember* m) : data(m), next(nullptr) {}
};

// Linked List Class
class CrewLinkedList {
private:
    CrewNode* head;
    CrewNode* tail;
    int size;

    // Helper for case-insensitive string compare
    static bool strCaseEq(std::string a, std::string b) {
        if(a.size() != b.size()) return false;
        for(size_t i=0; i<a.size(); i++) {
            if(tolower(a[i]) != tolower(b[i])) return false;
        }
        return true;
    }

public:
    CrewLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    
    ~CrewLinkedList() {
        clear();
    }

    int getSize() const { return size; }
    CrewNode* getHead() const { return head; }

    // Insert Sorted
    void insertSorted(CrewMember* member, bool (*comp)(const CrewMember*, const CrewMember*)) {
        CrewNode* newNode = new CrewNode(member);
        
        if (!head) {
            head = tail = newNode;
            size++;
            return;
        }


        // Insert at head
        if (comp(member, head->data)) {
            newNode->next = head;
            head = newNode;
            size++;
            return;
            
        }

        // Insert middle or end
        CrewNode* current = head;
        while (current->next && !comp(member, current->next->data)) {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;
        
        if (newNode->next == nullptr) {
            tail = newNode;
            
        }
        
        size++;
    }
    
    

    // Search by ID
    void searchByID(int id) const {
        bool found = false;
        CrewNode* curr = head;
        while (curr) {
            if (curr->data->getID() == id) {
                std::cout << "FOUND: " << *(curr->data) << "\n";
                found = true;
            }
            curr = curr->next;
        }
        if (!found) std::cout << "No member found with ID: " << id << "\n";
    }

    // Search by Name
    void searchByName(std::string first, std::string last) const {
        bool found = false;
        CrewNode* curr = head;
        while (curr) {
            if (strCaseEq(curr->data->getFirstName(), first) && 
                strCaseEq(curr->data->getLastName(), last)) {
                std::cout << "FOUND: " << *(curr->data) << "\n";
                found = true;
            }
            curr = curr->next;
        }
        if (!found) std::cout << "No match for " << first << " " << last << "\n";
    }

    // Remove by Name 
    void removeByName(std::string first, std::string last) {
        if (!head) return;

        // Handle head removals
        while (head && strCaseEq(head->data->getFirstName(), first) && 
               strCaseEq(head->data->getLastName(), last)) {
            CrewNode* temp = head;
            head = head->next;
            delete temp->data; 
            delete temp;
            size--;
        }

        if (!head) {
            tail = nullptr;
            return;
        }

        // Handle body removals
        CrewNode* curr = head;
        while (curr->next) {
            if (strCaseEq(curr->next->data->getFirstName(), first) && 
                strCaseEq(curr->next->data->getLastName(), last)) {
                CrewNode* temp = curr->next;
                curr->next = temp->next;
                if (temp == tail) tail = curr;
                delete temp->data;
                delete temp;
                size--;
            } else {
                curr = curr->next;
            }
        }
    }

    void clear() {
        CrewNode* curr = head;
        while (curr) {
            CrewNode* nextNode = curr->next;
            delete curr->data;
            delete curr;
            curr = nextNode;
        }
        head = tail = nullptr;
        size = 0;
    }

    void print(const std::string& title) const {
        std::cout << "\n--- " << title << " ---\n";
        if (!head) {
            std::cout << "List is empty.\n";
            return;
        }
        CrewNode* curr = head;
        while (curr) {
            std::cout << *(curr->data) << "\n\n";
            curr = curr->next;
        }
    }
};

#endif