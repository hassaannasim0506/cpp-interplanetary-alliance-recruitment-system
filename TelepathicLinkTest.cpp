#include "TelepathicLinkTest.hpp"

using namespace std;

// default constructor – sets all values to zero
TelepathicLinkTest::TelepathicLinkTest() 
    : signalStrength(0), cognitiveLink(0), empathicOveraly(0), cognitiveResistance(0), total(0) {}

// constructor with inputs – values to 0–10
TelepathicLinkTest::TelepathicLinkTest(int ss, int cl, int eo, int cr) {
    // basic range checking for each field
    signalStrength      = (ss >= 0 && ss <= 10) ? ss : 0;
    cognitiveLink       = (cl >= 0 && cl <= 10) ? cl : 0;
    empathicOveraly     = (eo >= 0 && eo <= 10) ? eo : 0;
    cognitiveResistance = (cr >= 0 && cr <= 10) ? cr : 0;

    // getting total score
    total = signalStrength + cognitiveLink + empathicOveraly + cognitiveResistance;
}

// returns overall link score
int TelepathicLinkTest::getTotal() const {
    return total;
}

// prints all test values in one line
void TelepathicLinkTest::print(ostream& os) const {
    os << "        Link Test: [SS:" << signalStrength 
       << " CL:" << cognitiveLink 
       << " EO:" << empathicOveraly
       << " CR:" << cognitiveResistance 
       << " Total:" << total << "]";
}
