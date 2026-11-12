#include <iostream>
#include <utility>
#include "temperature.h"
#include "temperature_set.h"

void TemperatureSet::resize(std::size_t new_capacity)
{
    Temperature *new_data = new Temperature[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
        new_data[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

std::size_t TemperatureSet::indexOf(const Temperature &other) const
{
    for (std::size_t i = 0; i < size_; ++i)
    {
        if (data_[i] == other)
            return i;
    }
    return size_;
}

void TemperatureSet::swap(TemperatureSet &other) noexcept
{
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

TemperatureSet::TemperatureSet() : data_(nullptr), size_(0), capacity_(0) {}

TemperatureSet::TemperatureSet(std::size_t capacity) : data_(capacity > 0 ? new Temperature[capacity] : nullptr), size_(0), capacity_(capacity) {}

TemperatureSet::TemperatureSet(const Temperature *arr, std::size_t size) : data_(nullptr), size_(0), capacity_(0)
{
    if (arr != nullptr && size > 0)
    {
        resize(size);
        for (std::size_t i = 0; i < size; ++i)
        {
            add(arr[i]);
        }
    }
}

TemperatureSet::TemperatureSet(const TemperatureSet &other) : data_(other.capacity_ > 0 ? new Temperature[other.capacity_] : nullptr), size_(other.size_), capacity_(other.capacity_)
{
    for (std::size_t i = 0; i < size_; ++i)
    {
        data_[i] = other.data_[i];
    }
}

TemperatureSet::TemperatureSet(TemperatureSet &&other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
{
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

TemperatureSet &TemperatureSet::operator=(const TemperatureSet &other)
{
    if (this != &other)
    {
        TemperatureSet tmp(other);
        swap(tmp);
    }
    return *this;
}

TemperatureSet &TemperatureSet::operator=(TemperatureSet &&other) noexcept
{
    if (this != &other)
    {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

TemperatureSet::~TemperatureSet()
{
    delete[] data_;
}

bool TemperatureSet::add(const Temperature &other)
{
    if (indexOf(other) != size_)
        return false;
    if (size_ == capacity_)
    {
        resize(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_] = other;
    ++size_;
    return true;
}

bool TemperatureSet::remove(const Temperature &other)
{
    std::size_t idx = indexOf(other);
    if (idx == size_)
        return false;
    for (std::size_t i = idx; i + 1 < size_; ++i)
    {
        data_[i] = std::move(data_[i + 1]); // сдвиг с сохранением порядка
    }
    --size_;
    return true;
}

bool TemperatureSet::contains(const Temperature &other) const
{
    return indexOf(other) != size_;
}

bool TemperatureSet::operator()(const Temperature &other) const
{
    return contains(other);
}

std::size_t TemperatureSet::size() const
{
    return size_;
}

bool TemperatureSet::empty() const
{
    return size_ == 0;
}

TemperatureSet &TemperatureSet::operator+=(const Temperature &other)
{
    add(other);
    return *this;
}

TemperatureSet &TemperatureSet::operator-=(const Temperature &other)
{
    remove(other);
    return *this;
}

TemperatureSet TemperatureSet::operator|(const TemperatureSet &other) const
{
    TemperatureSet result(*this);
    for (std::size_t i = 0; i < other.size_; ++i)
    {
        result.add(other.data_[i]);
    }
    return result;
}

TemperatureSet TemperatureSet::operator&(const TemperatureSet &other) const
{
    TemperatureSet result;
    for (std::size_t i = 0; i < size_; ++i)
    {
        if (other.contains(data_[i]))
            result.add(data_[i]);
    }
    return result;
}

TemperatureSet TemperatureSet::operator-(const TemperatureSet &other) const
{
    TemperatureSet result;
    for (std::size_t i = 0; i < size_; ++i)
    {
        if (!other.contains(data_[i]))
            result.add(data_[i]);
    }
    return result;
}

bool TemperatureSet::operator==(const TemperatureSet &other) const
{
    if (size_ != other.size_)
    {
        return false;
    }
    for (std::size_t i = 0; i < size_; ++i)
    {
        if (!other.contains(data_[i]))
        {
            return false;
        }
    }
    return true;
}

bool TemperatureSet::operator!=(const TemperatureSet &other) const
{
    return !(*this == other);
}

std::ostream &operator<<(std::ostream &os, const TemperatureSet &set)
{
    if (set.size_ == 0)
    {
        return os << "{ }";
    }
    os << "{ ";
    for (std::size_t i = 0; i < set.size_; ++i)
    {
        if (i > 0)
        {
            os << ", ";
        }
        os << set.data_[i];
    }
    os << " }";
    return os;
}
