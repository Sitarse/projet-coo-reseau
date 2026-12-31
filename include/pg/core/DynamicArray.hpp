#pragma once

#include <cstddef>

namespace pg {

    /**
     * @brief A list that can grow. We made it because std::vector is not allowed.
     *
     * @tparam ListItem Type of the items. It needs a default constructor and it must be copyable.
     * @invariant get_size() <= get_capacity().
     */
    template <typename ListItem>
    class DynamicArray {

    private:
        ListItem* items = nullptr; ///< The items.
        std::size_t size = 0;      ///< Number of items.
        std::size_t capacity = 0;  ///< Space for this many items.

    public:
        /**
         * @brief Makes an empty array.
         *
         * @post get_size() == 0.
         */
        DynamicArray() = default;

        /**
         * @brief Makes an empty array with space for some items.
         *
         * @param start_capacity Number of items.
         * @post get_size() == 0 and get_capacity() >= start_capacity.
         */
        explicit DynamicArray(std::size_t start_capacity);

        /** @brief Deletes all the memory. */
        ~DynamicArray();

        /**
         * @brief Copies another array.
         *
         * @param other Array to copy.
         * @post Same items as other.
         */
        DynamicArray(const DynamicArray& other);

        /**
         * @brief Replaces our items with a copy of another array.
         *
         * @param other Array to copy.
         * @return This array.
         * @post Same items as other.
         */
        DynamicArray& operator=(const DynamicArray& other);

        /**
         * @brief Makes space for more items. It never gets smaller.
         *
         * @param new_capacity Number of items we want space for.
         * @post get_capacity() >= new_capacity. get_size() does not change.
         * @post If the array grows, old pointers to items do not work anymore.
         */
        void reserve(std::size_t new_capacity);

        /**
         * @brief Removes all items. The memory stays.
         *
         * @post get_size() == 0.
         */
        void clear();

        /**
         * @brief Adds a copy at the end.
         *
         * @param value Item to copy.
         * @post get_size() is 1 bigger.
         */
        void add(const ListItem& value);

        /**
         * @brief Removes the last item.
         *
         * @post get_size() is 1 smaller.
         * @throws std::out_of_range If the array is empty.
         */
        void remove_last();

        /**
         * @brief Gets an item. It does not check the index.
         *
         * @param index Position. The first one is 0.
         * @return The item.
         * @pre index < get_size().
         */
        ListItem& operator[](std::size_t index);

        /**
         * @brief Same, but we cannot change the item.
         *
         * @param index Position. The first one is 0.
         * @return The item.
         * @pre index < get_size().
         */
        const ListItem& operator[](std::size_t index) const;

        /**
         * @brief Gets an item. It checks the index.
         *
         * @param index Position. The first one is 0.
         * @return The item.
         * @throws std::out_of_range If index >= get_size().
         */
        ListItem& at(std::size_t index);

        /**
         * @brief Same, but we cannot change the item.
         *
         * @param index Position. The first one is 0.
         * @return The item.
         * @throws std::out_of_range If index >= get_size().
         */
        const ListItem& at(std::size_t index) const;

        /**
         * @brief First item. Used by for loops and std::sort.
         *
         * @return Pointer to the first item.
         */
        ListItem* begin();

        /**
         * @brief End of the array.
         *
         * @return Pointer after the last item.
         */
        ListItem* end();

        /**
         * @brief Same as begin(), but read only.
         *
         * @return Pointer to the first item.
         */
        const ListItem* begin() const;

        /**
         * @brief Same as end(), but read only.
         *
         * @return Pointer after the last item.
         */
        const ListItem* end() const;

        /**
         * @brief Gets the number of items.
         *
         * @return The number.
         */
        std::size_t get_size() const;

        /**
         * @brief Gets the number of items we have space for.
         *
         * @return The number.
         */
        std::size_t get_capacity() const;

        /**
         * @brief Is the array empty?
         *
         * @return True if get_size() == 0.
         */
        bool is_empty() const;
    };
}

#include "DynamicArray.inc"
