#include <iostream>
#include "SensorReadings.h"

int main()
{
    SensorReadings<float, 5> temperature;
    SensorReadings<int, 10> pressure;
    SensorReadings<double, 20> humidity;

    // Датчик движения
    SensorReadings<bool, 8> motionSensor;

    return 0;
}
