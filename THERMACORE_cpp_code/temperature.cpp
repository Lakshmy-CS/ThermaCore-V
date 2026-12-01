#include "temperature.h"
#include "runtime.h"

inline int abs_int(int x) { return (x < 0) ? -x : x; }


ThermalCalculator::AnalysisResult ThermalCalculator::process_reading (int raw_temp, int delta_time_ms)
{
    int previous_filtered = filtered_temp;
    int rate = 0;

    int error = abs_int(raw_temp - previous_filtered);

    if (error > 100)          // 10°C
        dynamic_alpha = 100;

    else
        dynamic_alpha=ALPHA;

    if (is_first_reading)
    {
        filtered_temp = raw_temp;
        is_first_reading = false;
    }
    else
    {
        filtered_temp = div(
            mul(dynamic_alpha, raw_temp) +
            mul(100 - dynamic_alpha, previous_filtered),
            100 );

        if (delta_time_ms > 0)
        {
            rate =
                div(mul((filtered_temp - previous_filtered), 1000)
                , delta_time_ms);
        }   
    }
    
    return {filtered_temp, rate};
}