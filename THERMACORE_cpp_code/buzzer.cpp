#include "buzzer.h"



void ThermalBuzzer::update_alarm_state(int rate_of_change, int current_temp)
{
    if (rate_of_change >= 300 || current_temp >= ABSOLUTE_TEMP_LIMIT)
        current_level = ALARM_CRITICAL;
    else if (rate_of_change >= 150 || current_temp >= (ABSOLUTE_TEMP_LIMIT - 100))
        current_level = ALARM_WARNING;
    else
        current_level = ALARM_OFF;

    trigger_beep();
}


void ThermalBuzzer::trigger_beep()
{
    switch(current_level)
    {
        case ALARM_OFF:
            hardware_pin_state = false;
            GPIO_BUZZ_REG = 0; // ❌ Turn off buzzer pin at address 0x03000008
            break;

        case ALARM_WARNING:
            hardware_pin_state = !hardware_pin_state;
            GPIO_BUZZ_REG = 1; // ⚠️ Toggle beep
            break;

        case ALARM_CRITICAL:
            hardware_pin_state = true;
            GPIO_BUZZ_REG = 1; // 🚨 Constant siren active
            break;
    }
}