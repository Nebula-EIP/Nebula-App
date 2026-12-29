/**
 * @file node_list_capability.hpp
 * @brief Defines the capability for a module to provide custom nodes.
 *
 * @author Created by mathys-f
 * @date Created on 06-08-2026
 *
 * @author Last modified by ArthuryanLoheac
 * @date Last modified on 11-10-2026
 */

#pragma once

#include <list>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "../../graph/datatypes.hpp"
#include "../icapability.hpp"

namespace core {
namespace capa {

/**
 * @brief Metadata describing a node provided by a module.
 */
struct NodeMetadata {
    NodeType type_;  ///< Unique identifier for the node type within the module.
    std::string name_;         ///< Human-readable name of the node.
    std::string description_;  ///< Short description of the node's behavior.
    /// Where the node is listed in the editor's "Add Node" menu: folders
    /// separated by '/', e.g. "Flow/Loops". Empty: directly under the module.
    std::string category_;
};

/**
 * @brief Configuration data required to build a Node.
 */
struct NodeConfiguration {
    std::vector<Pin> input_pins_;     ///< The input pins for the node.
    std::vector<Pin> output_pins_;    ///< The output pins for the node.
    PropertyMap default_properties_;  ///< The default properties the node
                                      ///< should be initialized with.
};

/**
 * @brief Interface for the capability providing custom nodes.
 */
class INodeListCapability : public ICapability {
   public:
    virtual ~INodeListCapability() = default;

    /**
     * @brief Used by the core to retrieve the nodes the capability wants to
     * export.
     *
     * @param node_type Available id the capability must assign to one of its
     * nodes.
     *
     * @return A pointer to a string_view with the new node name, nullptr if all
     * the nodes of the capability have been assigned.
     */
    virtual const std::string_view *RegisterNode(
        NodeType node_type) const noexcept = 0;

    /**
     * @brief Queries the list of all nodes provided by this module.
     *
     * @return A list of metadata for all available nodes.
     */
    virtual std::vector<NodeMetadata> GetAvailableNodes() const noexcept = 0;

    /**
     * @brief Initializes the node list capability with the resolved property
     * types.
     *
     * @param property_types A map associating property names to their
     * corresponding PropertyTypeId. Required.
     */
    virtual void InitializePropertyTypes(
        const std::unordered_map<std::string, PropertyTypeId>
            &property_types) = 0;

    /**
     * @brief Retrieves the layout and default configuration for a specific node
     * type.
     *
     * @param type The NodeType identifier to get the configuration for.
     * Required.
     *
     * @return The configuration needed to build the specified node.
     */
    virtual NodeConfiguration GetNodeConfiguration(NodeType type) const = 0;

    /**
     * @brief Get the configuration of a node instance for its current
     * properties.
     *
     * Some nodes adapt their pins to their properties (a typed literal outputs
     * the type it holds). The editor calls this after each property change
     * and matches the returned pins with the node's pins by position.
     * The default implementation ignores the properties.
     *
     * @param type The node type.
     * @param properties The properties of the node instance.
     * @return The configuration matching these properties.
     */
    virtual NodeConfiguration ResolveNodeConfiguration(
        NodeType type, const PropertyMap &properties) const {
        (void)properties;
        return GetNodeConfiguration(type);
    }
};

/**
 * @brief Optional interface for modules whose nodes can adapt to a pin type.
 *
 * A node list can also implement this interface without changing the ABI of
 * INodeListCapability for modules that only provide default configurations.
 */
class IPinTypeNodeConfiguration {
   public:
    virtual ~IPinTypeNodeConfiguration() = default;

    /// Returns a complete creation configuration, or empty to use the default.
    virtual std::optional<NodeConfiguration> ConfigureNodeForPinType(
        NodeType type, DataType pin_type) const = 0;
};

/**
 * @brief Optional interface for modules with nodes whose pins depend on what
 * is connected to their inputs (a C operator computes in float as soon as one
 * operand is a float).
 *
 * The editor asks again each time an input is connected or disconnected, or
 * when the type of a connected output changes.
 */
class IInputTypedNodeConfiguration {
   public:
    virtual ~IInputTypedNodeConfiguration() = default;

    /**
     * @brief Get the configuration of a node instance for its properties and
     * its connected inputs.
     *
     * An input accepts what is connected to it by returning a pin of that very
     * type. Any other type refuses the connection.
     *
     * @param type The node type.
     * @param properties The properties of the node instance.
     * @param connected_types For each input pin, by position, the type of the
     * output connected to it, 0 when it is not connected.
     *
     * @return The configuration, or empty when the pins of this node do not
     * depend on its connections: its types must then match strictly.
     */
    virtual std::optional<NodeConfiguration> ResolveConnectedNode(
        NodeType type, const PropertyMap &properties,
        const std::vector<DataType> &connected_types) const = 0;

    /**
     * @brief Explains to the user why the inputs of a node refuse a type.
     *
     * @return The message, empty when the module has nothing more precise to
     * say than "these types do not match".
     */
    virtual std::string InputRefusalReason(NodeType type,
                                           const PropertyMap &properties,
                                           DataType refused) const {
        (void)type;
        (void)properties;
        (void)refused;
        return {};
    }

    /**
     * @brief Get the properties to show in the fields of a node.
     *
     * Lets a field show what the connections make of a setting (the type an
     * operator really computes in). Only the display changes: the result is
     * passed to the renderer capability and never stored in the node.
     *
     * @param connected_types Same as ResolveConnectedNode.
     *
     * @return The properties of the node, as is by default.
     */
    virtual PropertyMap DisplayProperties(
        NodeType type, const PropertyMap &properties,
        const std::vector<DataType> &connected_types) const {
        (void)type;
        (void)connected_types;
        return properties;
    }
};

/**
 * @brief Reusable node list capability backed by registered nodes.
 *
 * Modules register their nodes with their configuration before the core assigns
 * IDs.
 */
class NodeListCapability final : public INodeListCapability {
   public:
    NodeListCapability() = default;
    ~NodeListCapability() override = default;

    /**
     * @brief Register a node for the module.
     *
     * @param name The human-readable name of the node.
     * @param description The description of the node.
     * @param config The configuration of the node.
     * @param category Folders of the node in the "Add Node" menu, separated
     * by '/' (e.g. "Flow/Loops"). Empty: directly under the module.
     * @throws NodeAlreadyExistsException if a node with the same name is
     * already registered.
     */
    void RegisterNode(std::string name, std::string description,
                      NodeConfiguration config, std::string category = {});

    const std::string_view *RegisterNode(
        NodeType node_type) const noexcept override;

    std::vector<NodeMetadata> GetAvailableNodes() const noexcept override;

    void InitializePropertyTypes(
        const std::unordered_map<std::string, PropertyTypeId> &property_types)
        override;

    NodeConfiguration GetNodeConfiguration(NodeType type) const override;

   private:
    struct PendingNode {
        std::string name_;
        std::string description_;
        NodeConfiguration config_;
        std::string category_;
    };

    std::list<PendingNode> pending_nodes_;
    mutable std::vector<std::string_view> pending_names_;
    mutable std::size_t next_node_index_ = 0;

    mutable std::vector<NodeMetadata> available_nodes_;
    mutable std::unordered_map<NodeType, NodeConfiguration> node_configs_;
    mutable std::unordered_map<std::string, PropertyTypeId> property_types_;
};

}  // namespace capa
}  // namespace core
