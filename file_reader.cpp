#include <iostream>
#include <fstream>

#include "file_reader.h"

int readBanks(Bank banks[], int maxSize)
{
    std::ifstream file{"data.txt"};

    if (!file.is_open())
    {
        std::cout << "Failed to open data.txt\n";
        return -1;
    }

    int size{0};

    while (size < maxSize &&
           file >> banks[size].name >> banks[size].buy >> banks[size].sell)
    {
        file.ignore(1);

        if (!std::getline(file, banks[size].address))
        {
            break;
        }

        ++size;
    }

    return size;
}