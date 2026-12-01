#include "runtime.h"

int mul(int a, int b)
{
    int result = 0;
    bool negative = false;

    if (a < 0)
    {
        a = -a;
        negative = !negative;
    }

    if (b < 0)
    {
        b = -b;
        negative = !negative;
    }

    while (b > 0)
    {
        if (b & 1)
            result += a;

        a <<= 1;
        b >>= 1;
    }

    return negative ? -result : result;
}

int div(int a, int b)
{
    if (b == 0)
        return 0;    // Handle divide-by-zero however you prefer

    bool negative = false;

    if (a < 0)
    {
        a = -a;
        negative = !negative;
    }

    if (b < 0)
    {
        b = -b;
        negative = !negative;
    }

    int quotient = 0;

    while (a >= b)
    {
        a -= b;
        quotient++;
    }

    return negative ? -quotient : quotient;
}