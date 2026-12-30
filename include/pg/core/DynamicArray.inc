#pragma once

#include "DynamicArray.hpp"

#include <stdexcept>

namespace pg {

    template <typename ListItem>
    DynamicArray<ListItem>::DynamicArray(std::size_t start_capacity) {
        reserve(start_capacity);
    }

    template <typename ListItem>
    DynamicArray<ListItem>::~DynamicArray() {
        delete[] items;
    }

    template <typename ListItem>
    DynamicArray<ListItem>::DynamicArray(const DynamicArray& other) {
        
        if (other.size > 0) {
            items = new ListItem[other.size];
            size = other.size;
            capacity = other.size;
            
            for (std::size_t index = 0; index < size; index++) {
                items[index] = other.items[index];
            }
        }
    }

    template <typename ListItem>
    DynamicArray<ListItem>& DynamicArray<ListItem>::operator=(const DynamicArray& other) {
        
        ListItem* new_items = nullptr;

        if (this == &other) {
            return *this;
        }
        
        if (other.size > 0) {
            new_items = new ListItem[other.size];
            for (std::size_t index = 0; index < other.size; index++) {
                new_items[index] = other.items[index];
            }
        }
        
        delete[] items;
        items = new_items;
        size = other.size;
        capacity = other.size;
        return *this;
    }

    template <typename ListItem>
    std::size_t DynamicArray<ListItem>::get_size() const {
        return size;
    }

    template <typename ListItem>
    std::size_t DynamicArray<ListItem>::get_capacity() const {
        return capacity;
    }

    template <typename ListItem>
    bool DynamicArray<ListItem>::is_empty() const {
        return size == 0;
    }

    template <typename ListItem>
    void DynamicArray<ListItem>::reserve(std::size_t new_capacity) {
        if (new_capacity <= capacity) {
            return;
        }

        ListItem* new_items = new ListItem[new_capacity];
        for (std::size_t index = 0; index < size; index++) {
            new_items[index] = items[index];
        }

        delete[] items;
        items = new_items;
        capacity = new_capacity;
    }

    template <typename ListItem>
    void DynamicArray<ListItem>::clear() {
        size = 0;
    }

    template <typename ListItem>
    void DynamicArray<ListItem>::add(const ListItem& value) {
        ListItem copy = value;
        if (size == capacity) {
            if (capacity == 0) {
                reserve(4);
            } 
            else {
                reserve(capacity * 2);
            }
        }
        items[size] = copy;
        size++;
    }

    template <typename ListItem>
    void DynamicArray<ListItem>::remove_last() {
        if (size == 0) {
            throw std::out_of_range("DynamicArray::remove_last: empty array");
        }
        size--;
    }

    template <typename ListItem>
    ListItem& DynamicArray<ListItem>::operator[](std::size_t index) {
        return items[index];
    }

    template <typename ListItem>
    const ListItem& DynamicArray<ListItem>::operator[](std::size_t index) const {
        return items[index];
    }

    template <typename ListItem>
    ListItem& DynamicArray<ListItem>::at(std::size_t index) {
        if (index >= size) {
            throw std::out_of_range("DynamicArray::at: index out of range");
        }
        return items[index];
    }

    template <typename ListItem>
    const ListItem& DynamicArray<ListItem>::at(std::size_t index) const {
        if (index >= size) {
            throw std::out_of_range("DynamicArray::at: index out of range");
        }
        return items[index];
    }

    template <typename ListItem>
    ListItem* DynamicArray<ListItem>::begin() {
        return items;
    }

    template <typename ListItem>
    ListItem* DynamicArray<ListItem>::end() {
        return items + size;
    }

    template <typename ListItem>
    const ListItem* DynamicArray<ListItem>::begin() const {
        return items;
    }

    template <typename ListItem>
    const ListItem* DynamicArray<ListItem>::end() const {
        return items + size;
    }
}
