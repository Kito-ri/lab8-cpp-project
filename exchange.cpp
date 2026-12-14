#include "exchange.h"

bool isBelarusbank(const Bank *bank)
{
    return bank->name == "Беларусбанк";
}

bool isCheapBank(const Bank *bank)
{
    return bank->sell < 2.5;
}

int filterBanks(
    Bank banks[],
    int size,
    Bank *selected[],
    BankFilter filter)
{
    int count{};

    for (int i{}; i < size; ++i)
    {
        if (filter(&banks[i]))
        {
            selected[count++] = &banks[i];
        }
    }

    return count;
}