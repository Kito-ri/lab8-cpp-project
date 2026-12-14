#include <iostream>
#include <iomanip>
#include "constants.h"
#include "bank.h"
#include "file_reader.h"

void showBanks(const Bank banks[], int size);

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

    showBanks(banks, size);
}

void showBanks(const Bank banks[], int size)
{
    std::cout << '\n';

    std::cout << std::left
              << std::setw(30) << "Bank"
              << std::setw(10) << "Buy"
              << std::setw(10) << "Sell"
              << "Address\n";

    std::cout << std::string(90, '-') << '\n';

    std::cout << std::fixed
              << std::setprecision(3);

    for (int i{0}; i < size; ++i)
    {
        std::cout << std::left
                  << std::setw(30) << banks[i].name
                  << std::setw(10) << banks[i].buy
                  << std::setw(10) << banks[i].sell
                  << banks[i].address << '\n';
    }
}