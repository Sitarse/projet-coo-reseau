#pragma once

#include "pg/core/DynamicArray.hpp"

#include <cstddef>
#include <string>

namespace pg {

    /** @brief One setting from the file, like pmax=60. */
    struct ParamEntry {
        std::string key;   ///< Name, like pmax.
        std::string value; ///< Value, like 60.
    };

    /**
     * @brief All the settings of one node. It works like a small std::map.
     *
     * @invariant The same key is never there two times.
     */
    class ParamMap {
        private:
            DynamicArray<ParamEntry> entries; ///< The settings.

        public:
            /**
             * @brief Adds a setting.
             *
             * @param key Name of the setting.
             * @param value Value of the setting.
             * @post has(key) is true.
             * @throws std::runtime_error If the key is already there.
             */
            void set(const std::string& key, const std::string& value);

            /**
             * @brief Is the key there?
             *
             * @param key Name of the setting.
             * @return True if yes.
             */
            bool has(const std::string& key) const;

            /**
             * @brief Gets the value as text.
             *
             * @param key Name of the setting.
             * @return The text.
             * @throws std::runtime_error If the key is not there.
             */
            const std::string& get_text(const std::string& key) const;

            /**
             * @brief Gets the value as a number.
             *
             * @param key Name of the setting.
             * @return The number.
             * @throws std::runtime_error If the key is not there or the value is not a number.
             */
            double get_number(const std::string& key) const;

            /**
             * @brief Gets the value as a whole number.
             *
             * @param key Name of the setting.
             * @return The number.
             * @throws std::runtime_error If the key is not there or the value is not a whole number
             *     (like 3.5).
             */
            int get_int(const std::string& key) const;

            /**
             * @brief Gets the number of settings.
             *
             * @return The number.
             */
            std::size_t get_size() const;

            /**
             * @brief Is there no setting?
             *
             * @return True if there is none.
             */
            bool is_empty() const;

            /**
             * @brief Gets all the settings.
             *
             * @return The settings, in the order we added them.
             */
            const DynamicArray<ParamEntry>& get_entries() const;
    };

}
