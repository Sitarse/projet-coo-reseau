#include "pg/core/ParamMap.hpp"

#include <stdexcept>

namespace pg {

void ParamMap::set(const std::string& key, const std::string& value) {
    if (has(key)) {
        throw std::runtime_error("Duplicate parameter '" + key + "'");
    }
    ParamEntry entry;
    entry.key = key;
    entry.value = value;
    entries.add(entry);
}

bool ParamMap::has(const std::string& key) const {
    for (const ParamEntry& entry : entries) {
        if (entry.key == key) {
            return true;
        }
    }
    return false;
}

const std::string& ParamMap::get_text(const std::string& key) const {
    for (const ParamEntry& entry : entries) {
        if (entry.key == key) {
            return entry.value;
        }
    }
    throw std::runtime_error("Missing required parameter '" + key + "'");
}

double ParamMap::get_number(const std::string& key) const {
    const std::string& text = get_text(key);
    try {
        std::size_t used_chars = 0;
        double number = std::stod(text, &used_chars);
        if (used_chars == text.size()) {
            return number;
        }
    } catch (const std::exception&) {
    }
    throw std::runtime_error("Invalid number for '" + key + "': '" + text + "'");
}

int ParamMap::get_int(const std::string& key) const {
    const std::string& text = get_text(key);
    try {
        std::size_t used_chars = 0;
        int number = std::stoi(text, &used_chars);
        if (used_chars == text.size()) {
            return number;
        }
    } catch (const std::exception&) {
    }
    throw std::runtime_error("Invalid integer for '" + key + "': '" + text + "'");
}

std::size_t ParamMap::get_size() const {
    return entries.get_size();
}

bool ParamMap::is_empty() const {
    return entries.is_empty();
}

const DynamicArray<ParamEntry>& ParamMap::get_entries() const {
    return entries;
}

}
