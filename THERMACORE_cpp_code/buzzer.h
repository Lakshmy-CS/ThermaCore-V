#ifndef BUZZER_H
#define BUZZER_H

// #define UART_DATA_REG  (*(volatile unsigned int*)0x02000000)
// #define GPIO_PWM_REG   (*(volatile unsigned int*)0x03000004)
// #define GPIO_BUZZ_REG  (*(volatile unsigned int*)0x03000008)
#define UART_DATA_REG  (*(volatile unsigned int*)0x000003E8)
#define GPIO_BUZZ_REG  (*(volatile unsigned int*)0x000003EC)
#define GPIO_PWM_REG   (*(volatile unsigned int*)0x000003F0)
#define GPIO_TEMP_REG  (*(volatile unsigned int*)0x000003F4)
const int ABSOLUTE_TEMP_LIMIT = 600;


enum AlarmLevel
{
    ALARM_OFF,
    ALARM_WARNING,
    ALARM_CRITICAL
};

class ThermalBuzzer
{
private:
    AlarmLevel current_level = ALARM_OFF;
    volatile bool hardware_pin_state = false;

public:
    void update_alarm_state(int rate_of_change, int current_temp);

    void trigger_beep();

    bool get_pin_state() const
    {
        return hardware_pin_state;
    }
};

#endif