#pragma once

#include <cstddef>
#include <utility>

// Абстрактный базовый класс для контейнеров, хранящих последовательность элементов.
template <typename T>
class List
{
public:
    virtual ~List() = default;

    // Добавляет элемент в конец контейнера.
    virtual void addBack(T value) = 0;

    // Вставляет элемент в позицию index.
    virtual void insertAt(std::size_t index, T value) = 0;

    // Удаляет элемент из позиции index.
    virtual void removeAt(std::size_t index) = 0;

    // Возвращает количество элементов.
    virtual std::size_t size() const = 0;
};
