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

};

// специализация bool
template <size_t WindowSize>
class SensorReadings<bool, WindowSize>
{
private:
    unsigned char readings[(WindowSize + 7) / 8];

};

#endif
