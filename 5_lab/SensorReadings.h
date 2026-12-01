#ifndef SENSORREADINGS_H
#define SENSORREADINGS_H

#include <iostream>
#include <cstddef>
#include <type_traits>

// Основной шаблон класса
template <typename T, std::size_t WindowSize>
class SensorReadings
{
private:
    static_assert(std::is_arithmetic<T>::value, "Тип должен быть арифметическим");

    static_assert(WindowSize > 0, "Должено быть больше нуля");

    T readings[WindowSize] = {};

    static std::size_t totalSensorsActive;

public:
    // Конструктор
    SensorReadings()
    {
        totalSensorsActive++;
    }

    // Конструктор копирования
    SensorReadings(const SensorReadings& other)
    {
        for (std::size_t i = 0; i < WindowSize; i++)
        {
            readings[i] = other.readings[i];
        }

        totalSensorsActive++;
    }

    // Деструктор
    ~SensorReadings()
    {
        totalSensorsActive--;
    }

    // Получение показания по индексу
    T getReading(std::size_t index) const
    {
        return readings[index];
    }

    // Получение количества активных датчиков
    static std::size_t getTotalSensorsActive()
    {
        return totalSensorsActive;
    }

    // Дружественная функция
    template <typename U, std::size_t W>
    friend void addReading(SensorReadings<U, W>& sensor, U value);
};


// Специализация класса для bool
template <std::size_t WindowSize>
class SensorReadings<bool, WindowSize>
{
private:
    static_assert(WindowSize > 0,
                  "Размер окна должен быть больше нуля");

    // Хранение bool по битам
    unsigned char readings[(WindowSize + 7) / 8] = {};

    static std::size_t totalSensorsActive;

public:
    // Конструктор
    SensorReadings()
    {
        totalSensorsActive++;
    }

    // Конструктор копирования
    SensorReadings(const SensorReadings& other)
    {
        for (std::size_t i = 0; i < (WindowSize + 7) / 8; i++)
        {
            readings[i] = other.readings[i];
        }

        totalSensorsActive++;
    }

    // Деструктор
    ~SensorReadings()
    {
        totalSensorsActive--;
    }

    // Получение значения конкретного бита
    bool getReading(std::size_t index) const
    {
        unsigned char mask = 1 << (index % 8);

        return (readings[index / 8] & mask) != 0;
    }

    // Получение количества активных датчиков
    static std::size_t getTotalSensorsActive()
    {
        return totalSensorsActive;
    }

    // Дружественная функция
    template <typename U, std::size_t W>
    friend void addReading(SensorReadings<U, W>& sensor, U value);
};

// Определение статического счётчика основного шаблона
template <typename T, std::size_t WindowSize>
std::size_t SensorReadings<T, WindowSize>::totalSensorsActive = 0;

// Определение статического счётчика специализации bool
template <std::size_t WindowSize>
std::size_t SensorReadings<bool, WindowSize>::totalSensorsActive = 0;

// Дружественная функция добавления нового показания
template <typename T, std::size_t WindowSize>
void addReading(SensorReadings<T, WindowSize>& sensor, T value)
{
    // Если тип bool, работаем с битами
    if (std::is_same<T, bool>::value)
    {
        // Сдвигаем все значения на одну позицию влево
        for (std::size_t i = 0; i < WindowSize - 1; i++)
        {
            bool nextValue = sensor.getReading(i + 1); // получили значение из след позиции

            unsigned char mask = 1 << (i % 8); // создаем маску для нужного бита

            if (nextValue)
            {
                sensor.readings[i / 8] |= mask; // выбирает нужный байт
            }
            else
            {
                sensor.readings[i / 8] &= static_cast<unsigned char>(~mask);
            }
        }

        // Записываем новое значение в последнюю позицию
        std::size_t lastIndex = WindowSize - 1;

        unsigned char mask = 1 << (lastIndex % 8);

        if (value)
        {
            sensor.readings[lastIndex / 8] |= mask;
        }
        else
        {
            sensor.readings[lastIndex / 8] &= static_cast<unsigned char>(~mask);
        }
    }
    else
    {
        // Сдвигаем обычный массив влево
        for (std::size_t i = 0; i < WindowSize - 1; i++)
        {
            sensor.readings[i] = sensor.readings[i + 1];
        }

        // Записываем новое значение в последнюю ячейку
        sensor.readings[WindowSize - 1] = value;
    }
}


// Вычисление скользящего среднего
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


// Вывод показаний обычного датчика
template <typename T, std::size_t WindowSize>
void printReadings(const SensorReadings<T, WindowSize>& sensor)
{
    for (std::size_t i = 0; i < WindowSize; i++)
    {
        std::cout << sensor.getReading(i) << " ";
    }

    std::cout << std::endl;
}


// Вывод показаний bool
template <std::size_t WindowSize>
void printReadings(const SensorReadings<bool, WindowSize>& sensor)
{
    for (std::size_t i = 0; i < WindowSize; i++)
    {
        if (sensor.getReading(i))
        {
            std::cout << "true ";
        }
        else
        {
            std::cout << "false ";
        }
    }

    std::cout << std::endl;
}

#endif
