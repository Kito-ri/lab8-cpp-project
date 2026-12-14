#include "processing.h"

double process(const Bank banks[], int size)
{
    if (size <= 0)
    {
        return 0.0;
    }

    double maximum{banks[0].sell - banks[0].buy};

    for (int i{1}; i < size; ++i)
    {
        double spread{banks[i].sell - banks[i].buy};

        if (spread > maximum)
        {
            maximum = spread;
        }
    }

    return maximum;
}