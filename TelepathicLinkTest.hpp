#ifndef TELEPATHICLINKTEST_HPP
#define TELEPATHICLINKTEST_HPP

#include <iostream>

// holds four telepathic metrics + total score
class TelepathicLinkTest {
private:
    int signalStrength;        // 0–10
    int cognitiveLink;         // 0–10
    int empathicOveraly;       // 0–10
    int cognitiveResistance;   // 0–10
    int total;                 // sum of all 4

public:
    // default constructor – zeros
    TelepathicLinkTest();

    // constructor with values – applies range checking
    TelepathicLinkTest(int ss, int cl, int eo, int cr);

    // returns overall sum
    int getTotal() const;

    // prints the test fields
    void print(std::ostream& os) const;
};

#endif
