#include "sorting.h"
#include "constants.h"

int compareBySpread(const Bank *a, const Bank *b)
{
    double x{a->sell - a->buy};
    double y{b->sell - b->buy};

    if (x > y)
        return -1;

    if (x < y)
        return 1;

    return 0;
}

int compareByName(const Bank *a, const Bank *b)
{
    if (a->name != b->name)
    {
        return a->name.compare(b->name);
    }

    return a->address.compare(b->address);
}

//бабл
void bubbleSort(
    Bank *banks[],
    int size,
    BankComparator compare)
{
    for (int i{}; i < size - 1; ++i)
    {
        bool swapped{false};

        for (int j{}; j < size - i - 1; ++j)
        {
            if (compare(banks[j], banks[j + 1]) > 0)
            {
                Bank *temp{banks[j]};

                banks[j] = banks[j + 1];
                banks[j + 1] = temp;

                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

static void mergeRange(
    Bank *banks[],
    Bank *temp[],
    int left,
    int right,
    BankComparator compare)
{
    if (left >= right)
        return;

    int middle{left + (right - left) / 2};

    mergeRange(banks, temp, left, middle, compare);
    mergeRange(banks, temp, middle + 1, right, compare);

    int i{left};
    int j{middle + 1};
    int k{left};

    while (i <= middle && j <= right)
    {
        if (compare(banks[i], banks[j]) <= 0)
        {
            temp[k++] = banks[i++];
        }
        else
        {
            temp[k++] = banks[j++];
        }
    }

    while (i <= middle)
    {
        temp[k++] = banks[i++];
    }

    while (j <= right)
    {
        temp[k++] = banks[j++];
    }

    for (int n{left}; n <= right; ++n)
    {
        banks[n] = temp[n];
    }
}

//рекурс
void mergeSort(
    Bank *banks[],
    int size,
    BankComparator compare)
{
    Bank *temp[MAX_BANKS]{};

    mergeRange(banks, temp, 0, size - 1, compare);
}