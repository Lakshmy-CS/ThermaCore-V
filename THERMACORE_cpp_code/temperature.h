#ifndef TEMPERATURE_H
#define TEMPERATURE_H

const int ALPHA = 20;    // 20%

class ThermalCalculator
{
private:
    int filtered_temp = 0;      // tenths of °C
    bool is_first_reading = true;
    int dynamic_alpha = ALPHA;  // percentage (0-100)

public:
    struct AnalysisResult
    {
        int filtered_temp;      // tenths of °C
        int rate_of_change;     // tenths of °C/s
    };

    AnalysisResult process_reading(int raw_temp,
                                   int delta_time_ms);
};

#endif