#pragma once

#include "pg/core/DynamicArray.hpp"

#include <cstddef>
#include <string>

namespace pg {

    struct ParamEntry {
        std::string key;
        std::string value;
    };

    class ParamMap {
        private:
            DynamicArray<ParamEntry> entries;

        public:
            void set(const std::string& key, const std::string& value);
            bool has(const std::string& key) const;

            const std::string& get_text(const std::string& key) const;
            double get_number(const std::string& key) const;
            int get_int(const std::string& key) const;

            std::size_t get_size() const;
            bool is_empty() const;
            const DynamicArray<ParamEntry>& get_entries() const;
    };

}
