#include "runtime.h"

extern "C" void _start()
{
    volatile int result = mul(5, 3); // expect 15

    // Store to a fixed, easy-to-find RAM address so you can watch it in sim
    *(volatile unsigned int*)0x100 = (unsigned int)result;

    while (1) {}
}