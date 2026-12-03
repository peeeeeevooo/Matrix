#pragma once

#include "List.h"

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class ArrayList : public List<T>
{
private:
    T* data;
    std::size_t count;
    std::size_t capacity;

    void ensureCapacity(std::size_t requiredCapacity)
    {
        if (requiredCapacity <= capacity)
            return;

        std::size_t newCapacity = capacity == 0 ? 4 : capacity;
        while (newCapacity < requiredCapacity)
            newCapacity *= 2;

        T* newData = new T[newCapacity];
        for (std::size_t index = 0; index < count; ++index)
            newData[index] = std::move(data[index]);

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    ArrayList() : data(nullptr), count(0), capacity(0) {}

    ~ArrayList() override
    {
        delete[] data;
    }

    ArrayList(const ArrayList&) = delete;
    ArrayList& operator=(const ArrayList&) = delete;

    void addBack(T value) override
    {
        ensureCapacity(count + 1);
        data[count] = std::move(value);
        ++count;
    }

    void insertAt(std::size_t index, T value) override
    {
        if (index > count)
            throw std::out_of_range("ArrayList: insertion index is out of range");

        ensureCapacity(count + 1);
        for (std::size_t position = count; position > index; --position)
            data[position] = std::move(data[position - 1]);

        data[index] = std::move(value);
        ++count;
    }

    void removeAt(std::size_t index) override
    {
        if (index >= count)
            throw std::out_of_range("ArrayList: removal index is out of range");

        for (std::size_t position = index; position + 1 < count; ++position)
            data[position] = std::move(data[position + 1]);

        --count;
    }

    std::size_t size() const override
    {
        return count;
    }

    bool empty() const
    {
        return count == 0;
    }

    T& get(std::size_t index)
    {
        if (index >= count)
            throw std::out_of_range("ArrayList: index is out of range");
        return data[index];
    }

    const T& get(std::size_t index) const
    {
        if (index >= count)
            throw std::out_of_range("ArrayList: index is out of range");
        return data[index];
    }
};
