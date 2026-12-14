#include <iostream>
#include <iomanip>
#include <limits>

#include "constants.h"
#include "bank.h"
#include "file_reader.h"
#include "exchange.h"
#include "sorting.h"
#include "processing.h"

int utf8Length(const std::string &text)
{
    int length{};

    for (unsigned char ch : text)
    {
        if ((ch & 0xC0) != 0x80)
            ++length;
    }

    return length;
}

// UTF-8
int utf8Width(const std::string &text, int width)
{
    return width + static_cast<int>(text.size()) - utf8Length(text);
}

// форматирован вывод
void showBanks(const Bank *const banks[], int size)
{
    if (size == 0)
    {
        std::cout << "No banks found!\n";
        return;
    }

    constexpr int BANK_WIDTH{20};
    constexpr int RATE_WIDTH{10};

    std::cout << '\n'
              << std::left
              << std::setw(BANK_WIDTH) << "Bank"
              << std::setw(RATE_WIDTH) << "Buy"
              << std::setw(RATE_WIDTH) << "Sell"
              << "Address\n"
              << std::string(80, '-') << '\n'
              << std::fixed
              << std::setprecision(3);

    for (int i{}; i < size; ++i)
    {
        std::cout
            << std::setw(utf8Width(banks[i]->name, BANK_WIDTH))
            << banks[i]->name
            << std::setw(RATE_WIDTH) << banks[i]->buy
            << std::setw(RATE_WIDTH) << banks[i]->sell
            << banks[i]->address << '\n';
    }
}

bool readChoice(int &choice)
{
    if (std::cin >> choice)
        return true;

    if (!std::cin.eof() && !std::cin.bad())
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        std::cout << "Invalid input!\n";
    }

    return false;
}

int main()
{
    std::cout << "Git Lab 8 - Variant 4: Currency exchange\n";
    std::cout << "Groupe: 26\n";

    Bank banks[MAX_BANKS]{};

    int size{readBanks(banks, MAX_BANKS)};

    if (size < 0)
        return 1;

    std::cout << "Loaded banks: " << size << '\n';

    Bank *selected[MAX_BANKS]{};

    BankSorter sortMethods[]{
        bubbleSort,
        mergeSort};

    BankComparator compareMethods[]{
        compareBySpread,
        compareByName};

    while (true)
    {
        std::cout << "\n===== MENU =====\n"
                  << "1. Show all banks\n"
                  << "2. Show Belarusbank branches\n"
                  << "3. Show banks with sell rate < 2.5\n"
                  << "4. Sort banks\n"
                  << "5. Show maximum currency spread\n"
                  << "0. Exit\n"
                  << "Choose: ";

        int choice{};

        if (!readChoice(choice))
        {
            if (!std::cin)
                return 0;

            continue;
        }

        int selectedSize{size};

        for (int i{}; i < size; ++i)
        {
            selected[i] = &banks[i];
        }

        switch (choice)
        {
        case 1:
            showBanks(selected, selectedSize);
            break;

        case 2:
            selectedSize = filterBanks(
                banks, size, selected, isBelarusbank);

            showBanks(selected, selectedSize);
            break;

        case 3:
            selectedSize = filterBanks(
                banks, size, selected, isCheapBank);

            showBanks(selected, selectedSize);
            break;

        case 4:
        {
            int method{};
            int criterion{};

            std::cout << "\n===== SORTING METHOD =====\n"
                      << "1. Bubble sort\n"
                      << "2. Merge sort\n"
                      << "Choose method: ";

            if (!readChoice(method))
            {
                if (!std::cin)
                    return 0;

                break;
            }

            if (method < 1 || method > 2)
            {
                std::cout << "Invalid method!\n";
                break;
            }

            std::cout << "\n===== SORTING CRITERION =====\n"
                      << "1. Spread descending\n"
                      << "2. Name and address ascending\n"
                      << "Choose criterion: ";

            if (!readChoice(criterion))
            {
                if (!std::cin)
                    return 0;

                break;
            }

            if (criterion < 1 || criterion > 2)
            {
                std::cout << "Invalid criterion!\n";
                break;
            }

            BankSorter sorter{
                sortMethods[method - 1]};

            BankComparator compare{
                compareMethods[criterion - 1]};

            sorter(selected, selectedSize, compare);

            showBanks(selected, selectedSize);

            break;
        }
        case 5:
            std::cout << "Maximum currency spread: "
                      << std::fixed
                      << std::setprecision(3)
                      << process(banks, size)
                      << '\n';
            break;
        case 0:
            return 0;

        default:
            std::cout << "Invalid choice!\n";
        }
    }
}