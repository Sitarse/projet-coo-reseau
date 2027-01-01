#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/core/ParamMap.hpp"
#include "pg/model/Node.hpp"

#include <string>

namespace pg {

/** @brief Creates nodes from their type name and file parameters. */
class NodeFactory {
public:
    /** @brief Function pointer that builds one type of node. */
    using CreatorFunction = Node* (*)(const std::string& name, const ParamMap& params);

private:
    /** @brief Link between a type word (like "solar") and its creation function. */
    struct CreatorEntry {
        std::string type;                  ///< Type word in the file.
        CreatorFunction create = nullptr;  ///< Function that builds the node.
    };

    DynamicArray<CreatorEntry> creators; ///< Registered node types (no std::map).

public:
    /**
     * @brief Registers a new node type in the factory.
     *
     * @param type Type word from the file, like "solar" or "gas".
     * @param creator Function that creates the node.
     * @throws std::runtime_error If type is empty, already registered, or creator is null.
     */
    void register_type(const std::string& type, CreatorFunction creator);

    /**
     * @brief Checks if a type is registered.
     *
     * @param type Type word to look for.
     * @return True if the factory knows this type.
     */
    bool has_type(const std::string& type) const;

    /**
     * @brief Creates a node matching the given type.
     *
     * @param type Type word, like "solar", "gas", "house".
     * @param name Node name, like "S1" or "G1".
     * @param params Key/value parameters parsed from the file.
     * @return Newly allocated Node pointer (caller or Grid must delete it).
     * @throws std::runtime_error If the type is unknown or a parameter is missing/invalid.
     */
    Node* create(const std::string& type, const std::string& name, const ParamMap& params) const;

    /**
     * @brief Builds a factory pre-filled with all built-in grid equipment types.
     *
     * @return Ready-to-use NodeFactory.
     */
    static NodeFactory create_default();
};

}
