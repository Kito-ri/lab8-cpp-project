#include <iostream>
#include <iomanip>
#include "constants.h"
#include "bank.h"
#include "file_reader.h"

int utf8Width(const std::string &text, int width);
int utf8Length(const std::string &text);
void showBanks(const Bank banks[], int size);

int main()
{
    std::cout << "Git Lab 8 - merged version\n";
    std::cout << "Groupe: 26\n";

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
    constexpr int BANK_WIDTH{20};
    constexpr int RATE_WIDTH{10};

    std::cout << '\n';

    std::cout << std::left
              << std::setw(BANK_WIDTH) << "Bank"
              << std::setw(RATE_WIDTH) << "Buy"
              << std::setw(RATE_WIDTH) << "Sell"
              << "Address\n";

    std::cout << std::string(80, '-') << '\n';

    std::cout << std::fixed
              << std::setprecision(3);

    for (int i{0}; i < size; ++i)
    {
        std::cout << std::left
                  << std::setw(utf8Width(banks[i].name, BANK_WIDTH))
                  << banks[i].name
                  << std::setw(RATE_WIDTH) << banks[i].buy
                  << std::setw(RATE_WIDTH) << banks[i].sell
                  << banks[i].address << '\n';
    }
}

int utf8Length(const std::string &text)
{
    int length{0};

    for (unsigned char ch : text)
    {
        if ((ch & 0xC0) != 0x80)
        {
            ++length;
        }
    }

    return length;
}

int utf8Width(const std::string &text, int width)
{
    return width + static_cast<int>(text.size()) - utf8Length(text);
}