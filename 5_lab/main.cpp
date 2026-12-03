#include <windows.h>
#include <iostream>
#include <fstream>
#include "SensorReadings.h"

/**
 * @brief Главная функция программы.
 * @return 0 При успешном завершении программы.
 * @return 1 Если файл не удалось открыть или возникла ошибка чтения.
 */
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

    SensorReadings<float, 5> floatSensors[3];
    SensorReadings<int, 5> intSensors[2];
    SensorReadings<double, 5> doubleSensors[3];
    SensorReadings<bool, 8> boolSensors[2];

    int floatCounts[3] = {5, 6, 8};
    int intCounts[2] = {5, 8};
    int doubleCounts[3] = {5, 6, 8};

    /**
     * @brief Считывание показаний датчиков типа float.
     */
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

        addReading(floatSensors[i], 20.0f);

        printReadings(floatSensors[i]);
        std::cout << "Среднее значение: " << computeMovingAverage(floatSensors[i]) << std::endl;
        std::cout << "Максимум: " << getMaxReading(floatSensors[i]) << std::endl;
        std::cout << std::endl;
    }

    /**
     * @brief Считывание показаний датчиков типа int.
     */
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

        addReading(intSensors[i], 70);

        printReadings(intSensors[i]);
        std::cout << "Среднее значение: " << computeMovingAverage(intSensors[i]) << std::endl;
        std::cout << "Максимум: " << getMaxReading(intSensors[i]) << std::endl;
        std::cout << std::endl;
    }

    /**
     * @brief Считывание показаний датчиков типа double.
     */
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

        addReading(doubleSensors[i], 70.0);

        printReadings(doubleSensors[i]);
        std::cout << "Среднее значение: " << computeMovingAverage(doubleSensors[i]) << std::endl;
        std::cout << "Максимум: " << getMaxReading(doubleSensors[i]) << std::endl;
        std::cout << std::endl;
    }

    /**
     * @brief Считывание показаний датчиков типа bool.
     */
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

        addReading(boolSensors[i], true);

        printReadings(boolSensors[i]);
        std::cout << "Максимум: " << (getMaxReading(boolSensors[i]) ? "true" : "false") << std::endl;
        std::cout << std::endl;
    }

    file.close();

    // макс по типам

    float maxFloat = getMaxReading(floatSensors[0]);
    for (int i = 1; i < 3; i++)
    {
        float m = getMaxReading(floatSensors[i]);
        if (m > maxFloat) maxFloat = m;
    }
    std::cout << "Максимум среди всех float-датчиков: " << maxFloat << std::endl;

    int maxInt = getMaxReading(intSensors[0]);
    for (int i = 1; i < 2; i++)
    {
        int m = getMaxReading(intSensors[i]);
        if (m > maxInt) maxInt = m;
    }
    std::cout << "Максимум среди всех int-датчиков: " << maxInt << std::endl;

    double maxDouble = getMaxReading(doubleSensors[0]);
    for (int i = 1; i < 3; i++)
    {
        double m = getMaxReading(doubleSensors[i]);
        if (m > maxDouble) maxDouble = m;
    }
    std::cout << "Максимум среди всех double-датчиков: " << maxDouble << std::endl;

    bool maxBool = getMaxReading(boolSensors[0]);
    for (int i = 1; i < 2; i++)
    {
        bool m = getMaxReading(boolSensors[i]);
        if (m > maxBool) maxBool = m;
    }
    std::cout << "Максимум среди всех bool-датчиков: " << (maxBool ? "true" : "false") << std::endl;

    // общий максимум

    double globalMax = static_cast<double>(maxFloat);

    if (static_cast<double>(maxInt) > globalMax)
        globalMax = static_cast<double>(maxInt);

    if (maxDouble > globalMax)
        globalMax = maxDouble;

    if (static_cast<double>(maxBool) > globalMax)
        globalMax = static_cast<double>(maxBool);

    std::cout << "Максимум среди ВСЕХ датчиков всех типов: " << globalMax << std::endl;

    std::cout << "Количество float-датчиков: " << SensorReadings<float, 5>::getTotalSensorsActive() << std::endl;
    std::cout << "Количество int-датчиков: " << SensorReadings<int, 5>::getTotalSensorsActive() << std::endl;
    std::cout << "Количество double-датчиков: " << SensorReadings<double, 5>::getTotalSensorsActive() << std::endl;
    std::cout << "Количество bool-датчиков: " << SensorReadings<bool, 8>::getTotalSensorsActive() << std::endl;

    return 0;
}