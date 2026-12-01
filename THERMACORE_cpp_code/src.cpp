#include "temperature.h"
#include "buzzer.h"


int main();

extern "C" void _start()
{
    main();

    while (1)
    {
        // Inside your main loop while(1):
        UART_DATA_REG = 0x41; // Sends the letter 'A' over the TX pin!
    }
}

int main()
{
    ThermalCalculator calculator;
    ThermalBuzzer buzzer;

    // 30.5°C
    int raw_temp = 305;

    // 1 second
    int delta_time_ms = 1000;
    int count = 1;
    while (count<=5)
    {
        // Simulate sensor
        raw_temp += 5;       // +0.5°C

        if (raw_temp >= 325)
        {
            raw_temp += 400; // +40°C
        }

        auto result =
            calculator.process_reading(raw_temp,
                                       delta_time_ms);

        buzzer.update_alarm_state(result.rate_of_change, result.filtered_temp);
       *(volatile unsigned int*)(0x300 + count * 4) = result.filtered_temp;

        // Later:
        // raw_temp = ADC_read();
        // GPIO = buzzer.get_pin_state();
        *(volatile unsigned int*)(0x340 + count * 4) = (unsigned int)raw_temp;
        count++;
    }

    return 0;
}