#include <windows.h>
#include <iostream>
#include <fstream>
#include "SensorReadings.h"

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::ifstream file("readings.txt");

    if (!file.is_open())
    {
        std::cout << "Не удалось открыть файл readings.txt" << std::endl;
        return 1;
    }

    // Создаём датчики разных типов
    SensorReadings<float, 5> floatSensors[3];
    SensorReadings<int, 5> intSensors[2];
    SensorReadings<double, 5> doubleSensors[3];
    SensorReadings<bool, 8> boolSensors[2];

    int floatCounts[3] = {5, 6, 8};
    int intCounts[2] = {5, 8};
    int doubleCounts[3] = {5, 6, 8};

    // Читаем float
    for (int i = 0; i < 3; i++)
    {
        std::cout << "Датчик float " << i + 1 << ": ";

        for (int j = 0; j < floatCounts[i]; j++)
        {
            float value;

            if (!(file >> value))
            {
                std::cout << "\nОшибка чтения float!" << std::endl;
                return 1;
            }

            addReading(floatSensors[i], value);
        }

        printReadings(floatSensors[i]);
        std::cout << "Среднее значение: " << computeMovingAverage(floatSensors[i]) << std::endl;
        std::cout << std::endl;
    }

    // Читаем int
    for (int i = 0; i < 2; i++)
    {
        std::cout << "Датчик int " << i + 1 << ": ";

        for (int j = 0; j < intCounts[i]; j++)
        {
            int value;

            if (!(file >> value))
            {
                std::cout << "\nОшибка чтения int!" << std::endl;
                return 1;
            }

            addReading(intSensors[i], value);
        }

        printReadings(intSensors[i]);
        std::cout << "Среднее значение: " << computeMovingAverage(intSensors[i]) << std::endl;
        std::cout << std::endl;
    }

    // Читаем double
    for (int i = 0; i < 3; i++)
    {
        std::cout << "Датчик double " << i + 1 << ": ";

        for (int j = 0; j < doubleCounts[i]; j++)
        {
            double value;

            if (!(file >> value))
            {
                std::cout << "\nОшибка чтения double!" << std::endl;
                return 1;
            }

            addReading(doubleSensors[i], value);
        }

        printReadings(doubleSensors[i]);
        std::cout << "Среднее значение: " << computeMovingAverage(doubleSensors[i]) << std::endl;
        std::cout << std::endl;
    }

    // Читаем bool
    for (int i = 0; i < 2; i++)
    {
        std::cout << "Датчик bool " << i + 1 << ": ";

        for (int j = 0; j < 8; j++)
        {
            int value;

            if (!(file >> value) || (value != 0 && value != 1))
            {
                std::cout << "\nОшибка чтения bool!" << std::endl;
                return 1;
            }

            addReading(boolSensors[i], value == 1);
        }

        printReadings(boolSensors[i]);
        std::cout << std::endl;
    }

    file.close();

    // Выводим количество активных объектов
    std::cout << "Количество float-датчиков: " << SensorReadings<float, 5>::getTotalSensorsActive() << std::endl;
    std::cout << "Количество int-датчиков: " << SensorReadings<int, 5>::getTotalSensorsActive() << std::endl;
    std::cout << "Количество double-датчиков: " << SensorReadings<double, 5>::getTotalSensorsActive() << std::endl;
    std::cout << "Количество bool-датчиков: " << SensorReadings<bool, 8>::getTotalSensorsActive() << std::endl;

    return 0;
}
