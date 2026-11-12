#pragma once
#include <cstddef>
#include <iostream>
#include "temperature.h"

class TemperatureSet
{
private:
    Temperature *data_;
    std::size_t size_;
    std::size_t capacity_;

    void resize(std::size_t new_capacity);
    std::size_t indexOf(const Temperature &other) const;
    void swap(TemperatureSet &other) noexcept;

public:
    TemperatureSet();
    explicit TemperatureSet(std::size_t capacity);
    TemperatureSet(const Temperature *arr, std::size_t size);

    TemperatureSet(const TemperatureSet &other);
    TemperatureSet(TemperatureSet &&other) noexcept;
    TemperatureSet &operator=(const TemperatureSet &other);
    TemperatureSet &operator=(TemperatureSet &&other) noexcept;
    ~TemperatureSet();

    bool add(const Temperature &other);
    bool remove(const Temperature &other);
    bool contains(const Temperature &other) const;
    bool operator()(const Temperature &other) const;
    std::size_t size() const;
    bool empty() const;

    TemperatureSet &operator+=(const Temperature &other);
    TemperatureSet &operator-=(const Temperature &other);
    TemperatureSet operator|(const TemperatureSet &other) const;
    TemperatureSet operator&(const TemperatureSet &other) const;
    TemperatureSet operator-(const TemperatureSet &other) const;

    bool operator==(const TemperatureSet &other) const;
    bool operator!=(const TemperatureSet &other) const;
    friend std::ostream &operator<<(std::ostream &os, const TemperatureSet &other);
};
