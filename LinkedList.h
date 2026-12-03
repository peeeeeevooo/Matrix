#pragma once

#include "List.h"

#include <cstddef>
#include <stdexcept>
#include <utility>

// Самописный односвязный список.
template <typename T>
class LinkedList : public List<T>
{
private:
    struct Node
    {
        T value;
        Node* next;

        explicit Node(T item) : value(std::move(item)), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    std::size_t count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedList() override
    {
        clear();
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void addBack(T value) override
    {
        Node* newNode = new Node(std::move(value));

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        ++count;
    }

    void insertAt(std::size_t index, T value) override
    {
        if (index > count)
            throw std::out_of_range("LinkedList: insertion index is out of range");

        if (index == count)
        {
            addBack(std::move(value));
            return;
        }

        Node* newNode = new Node(std::move(value));

        if (index == 0)
        {
            newNode->next = head;
            head = newNode;
        }
        else
        {
            Node* previous = getNode(index - 1);
            newNode->next = previous->next;
            previous->next = newNode;
        }

        ++count;
    }

    void removeAt(std::size_t index) override
    {
        if (index >= count)
            throw std::out_of_range("LinkedList: removal index is out of range");

        Node* removedNode = nullptr;

        if (index == 0)
        {
            removedNode = head;
            head = head->next;
            if (head == nullptr)
                tail = nullptr;
        }
        else
        {
            Node* previous = getNode(index - 1);
            removedNode = previous->next;
            previous->next = removedNode->next;
            if (removedNode == tail)
                tail = previous;
        }

        delete removedNode;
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
        return getNode(index)->value;
    }

    const T& get(std::size_t index) const
    {
        return getNode(index)->value;
    }

    T& front()
    {
        if (empty())
            throw std::out_of_range("LinkedList: list is empty");
        return head->value;
    }

    const T& front() const
    {
        if (empty())
            throw std::out_of_range("LinkedList: list is empty");
        return head->value;
    }

    T& back()
    {
        if (empty())
            throw std::out_of_range("LinkedList: list is empty");
        return tail->value;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* nextNode = head->next;
            delete head;
            head = nextNode;
        }

        tail = nullptr;
        count = 0;
    }

private:
    Node* getNode(std::size_t index) const
    {
        if (index >= count)
            throw std::out_of_range("LinkedList: index is out of range");

        Node* current = head;
        for (std::size_t position = 0; position < index; ++position)
            current = current->next;

        return current;
    }
};
