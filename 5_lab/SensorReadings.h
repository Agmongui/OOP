#ifndef SENSORREADINGS_H
#define SENSORREADINGS_H

#include <iostream>
#include <cstddef>
#include <type_traits>

template <typename T, std::size_t WindowSize>
class SensorReadings
{
    // Разрешаем только арифметические типы
    static_assert(std::is_arithmetic<T>::value, "Ошибка, нужно только арифм тип данных");

private:
    T readings[WindowSize];

public:
    T getReading(std::size_t index) const
    {
        return readings[index];
    }

};

template <typename T, std::size_t WindowSize>
double computeMovingAverage(const SensorReadings<T, WindowSize>& sensor)
{
    double sum = 0;

    for (std::size_t i = 0; i < WindowSize; i++)
    {
        sum += sensor.getReading(i);
    }

    return sum / WindowSize;
}

template <typename T, std::size_t WindowSize>
void printReadings(const SensorReadings<T, WindowSize>& sensor)
{
    for (std::size_t i = 0; i < WindowSize; i++)
    {
        std::cout << sensor.getReading(i) << " ";
    }

    std::cout << std::endl;
}

// специализация bool
template <size_t WindowSize>
class SensorReadings<bool, WindowSize>
{
private:
    unsigned char readings[(WindowSize + 7) / 8];

};

#endif
