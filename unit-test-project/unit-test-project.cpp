#include <iostream>
#include <cmath>

#include "../main-project/processing.h"

bool check(const char *name, double actual, double expected)
{
    bool passed{std::abs(actual - expected) < 1e-9};

    std::cout << name << ": "
              << (passed ? "PASS" : "FAIL") << '\n';

    return passed;
}

int main()
{
    const Bank one[]{
        {"A", 2.0, 2.5, "Address A"}};

    const Bank several[]{
        {"A", 2.0, 2.1, "Address A"},
        {"B", 2.0, 2.8, "Address B"},
        {"C", 2.0, 2.3, "Address C"}};

    const Bank last[]{
        {"A", 3.0, 3.1, "Address A"},
        {"B", 3.0, 3.4, "Address B"}};

    int failed{};

    if (!check("Test 1: One bank", process(one, 1), 0.5))
        ++failed;

    if (!check("Test 2: Maximum in middle", process(several, 3), 0.8))
        ++failed;

    if (!check("Test 3: Maximum at end", process(last, 2), 0.4))
        ++failed;

    std::cout << "\nPassed: " << 3 - failed << "/3\n";

    return failed == 0 ? 0 : 1;
}