#ifndef SENSORREADINGS_H
#define SENSORREADINGS_H

#include <iostream>
#include <cstddef>

using namespace std;

template <typename T, size_t WindowSize>
class SensorReadings
{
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
