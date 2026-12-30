#pragma once

#include <cstddef>

namespace pg {

    template <typename ListItem>
    class DynamicArray {

    private:
        ListItem* items = nullptr;
        std::size_t size = 0;
        std::size_t capacity = 0;

    public:
        DynamicArray() = default;
        explicit DynamicArray(std::size_t start_capacity);
        
        ~DynamicArray();

        DynamicArray(const DynamicArray& other);
        DynamicArray& operator=(const DynamicArray& other);

        void reserve(std::size_t new_capacity);
        void clear();
        void add(const ListItem& value);
        void remove_last();

        ListItem& operator[](std::size_t index);
        const ListItem& operator[](std::size_t index) const;
        ListItem& at(std::size_t index);
        const ListItem& at(std::size_t index) const;

        ListItem* begin();
        ListItem* end();
        
        const ListItem* begin() const;
        const ListItem* end() const;

        std::size_t get_size() const;
        std::size_t get_capacity() const;
        bool is_empty() const;
    };
}

#include "DynamicArray.inc"
