#pragma once

#include "bank.h"

using BankFilter = bool (*)(const Bank*);

bool isBelarusbank(const Bank* bank);

bool isCheapBank(const Bank* bank);

int filterBanks(
    Bank banks[],
    int size,
    Bank* selected[],
    BankFilter filter
);