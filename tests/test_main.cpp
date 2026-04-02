#include <iostream>

void testConfig();
void testPayload();
void testTLV();
void testUDP();

int main() {
    std::cout << "Running Tests...\n\n";

    testConfig();
    testPayload();
    testTLV();
    testUDP();

    std::cout << "\nAll tests completed.\n";
    return 0;
}