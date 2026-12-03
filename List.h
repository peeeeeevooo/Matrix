#pragma once

#include <cstddef>
#include <utility>


template <typename T>
class List
{
public:
    virtual ~List() = default;


    virtual void addBack(T value) = 0;

  
    virtual void insertAt(std::size_t index, T value) = 0;

 
    virtual void removeAt(std::size_t index) = 0;


    virtual std::size_t size() const = 0;
};
