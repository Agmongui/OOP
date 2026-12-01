#include <windows.h>
#include <iostream>
#include "SensorReadings.h"
#include <string>

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    SensorReadings<float, 5> temperature;
    SensorReadings<int, 10> pressure;
    SensorReadings<double, 20> humidity;

    // Датчик движения
    SensorReadings<bool, 8> motionSensor;
    // Ошибка
    // SensorReadings<string, 5> test;

    printReadings(temperature);

    return 0;
}
