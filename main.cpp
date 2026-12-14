#include <iostream>
#include "constants.h"
#include "bank.h"
#include "file_reader.h"

int main()
{
    std::cout << "Git Lab 8 - merged version\n";

    Bank banks[MAX_BANKS]{};

    int size{readBanks(banks, MAX_BANKS)};

    if (size < 0)
    {
        return 1;
    }

    std::cout << "Loaded banks: " << size << '\n';
}