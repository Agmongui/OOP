#ifndef SENSORREADINGS_H
#define SENSORREADINGS_H

#include <cstddef>
#include <type_traits>
#include <iostream>

template <typename T, std::size_t WindowSize>
class SensorReadings
{
    static_assert(std::is_arithmetic<T>::value, "Only arithmetic types are supported");
    static_assert(WindowSize > 0, "WindowSize must be greater than zero");

private:
    T readings[WindowSize] = {};
    static std::size_t totalSensorsActive;

public:
    SensorReadings()
    {
        totalSensorsActive++;
    }

    SensorReadings(const SensorReadings& other)
    {
        for (std::size_t i = 0; i < WindowSize; i++)
            readings[i] = other.readings[i];

        totalSensorsActive++;
    }

    ~SensorReadings()
    {
        totalSensorsActive--;
    }

    T getReading(std::size_t index) const
    {
        return readings[index];
    }

    static std::size_t getTotalSensorsActive()
    {
        return totalSensorsActive;
    }

    template <typename U, std::size_t W>
    friend void addReading(SensorReadings<U, W>& sensor, U value);
};


template <std::size_t WindowSize>
class SensorReadings<bool, WindowSize>
{
    static_assert(WindowSize > 0, "WindowSize must be greater than zero");

private:
    unsigned char readings[(WindowSize + 7) / 8] = {};
    static std::size_t totalSensorsActive;

public:
    SensorReadings()
    {
        totalSensorsActive++;
    }

    SensorReadings(const SensorReadings& other)
    {
        for (std::size_t i = 0; i < (WindowSize + 7) / 8; i++)
            readings[i] = other.readings[i];

        totalSensorsActive++;
    }

    ~SensorReadings()
    {
        totalSensorsActive--;
    }

    bool getReading(std::size_t index) const
    {
        unsigned char mask = 1 << (index % 8);
        return (readings[index / 8] & mask) != 0;
    }

    static std::size_t getTotalSensorsActive()
    {
        return totalSensorsActive;
    }

    template <std::size_t W>
    friend void addReading(SensorReadings<bool, W>& sensor, bool value);
};


template <typename T, std::size_t WindowSize>
std::size_t SensorReadings<T, WindowSize>::totalSensorsActive = 0;

template <std::size_t WindowSize>
std::size_t SensorReadings<bool, WindowSize>::totalSensorsActive = 0;


// Добавление обычных показаний
template <typename T, std::size_t WindowSize>
void addReading(SensorReadings<T, WindowSize>& sensor, T value)
{
    for (std::size_t i = 0; i < WindowSize - 1; i++)
        sensor.readings[i] = sensor.readings[i + 1];

    sensor.readings[WindowSize - 1] = value;
}


// Добавление bool-показаний
template <std::size_t WindowSize>
void addReading(SensorReadings<bool, WindowSize>& sensor, bool value)
{
    for (std::size_t i = 0; i < WindowSize - 1; i++)
    {
        bool nextValue = sensor.getReading(i + 1);
        unsigned char mask = 1 << (i % 8);

        if (nextValue)
            sensor.readings[i / 8] |= mask;
        else
            sensor.readings[i / 8] &= static_cast<unsigned char>(~mask);
    }

    std::size_t lastIndex = WindowSize - 1;
    unsigned char mask = 1 << (lastIndex % 8);

    if (value)
        sensor.readings[lastIndex / 8] |= mask;
    else
        sensor.readings[lastIndex / 8] &= static_cast<unsigned char>(~mask);
}


// Скользящее среднее
template <typename T, std::size_t WindowSize>
double computeMovingAverage(const SensorReadings<T, WindowSize>& sensor)
{
    double sum = 0;

    for (std::size_t i = 0; i < WindowSize; i++)
        sum += sensor.getReading(i);

    return sum / WindowSize;
}


// Вывод обычных показаний
template <typename T, std::size_t WindowSize>
void printReadings(const SensorReadings<T, WindowSize>& sensor)
{
    for (std::size_t i = 0; i < WindowSize; i++)
        std::cout << sensor.getReading(i) << " ";

    std::cout << std::endl;
}


// Вывод bool-показаний
template <std::size_t WindowSize>
void printReadings(const SensorReadings<bool, WindowSize>& sensor)
{
    for (std::size_t i = 0; i < WindowSize; i++)
        std::cout << (sensor.getReading(i) ? "true" : "false") << " ";

    std::cout << std::endl;
}

#endif
