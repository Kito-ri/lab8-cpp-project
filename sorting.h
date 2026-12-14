#pragma once

#include "bank.h"

using BankComparator = int (*)(const Bank *, const Bank *);
using BankSorter = void (*)(Bank *[], int, BankComparator);

int compareBySpread(const Bank *a, const Bank *b);

int compareByName(const Bank *a, const Bank *b);

void bubbleSort(
    Bank *banks[],
    int size,
    BankComparator compare);

void mergeSort(
    Bank *banks[],
    int size,
    BankComparator compare);