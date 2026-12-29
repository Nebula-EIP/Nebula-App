/**
 * @file type_propagation.hpp
 * @brief Works out the pin types an edit of the graph leads to, before making
 * it
 *
 * @author Created by ArthuryanLoheac
 * @date Created on 29-12-2026
 *
 * @author Last modified by ArthuryanLoheac
 * @date Last modified on 29-12-2026
 */

#pragma once

#include <functional>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "core/graph/graph.hpp"
#include "core/modules/capabilities/node_list_capability.hpp"

namespace editor::ui {

/// Returns the display name of a data type (empty when unknown).
using TypeNameResolver = std::function<std::string(core::DataType)>;

/// Returns the title of a node.
using NodeTitleResolver = std::function<std::string(core::NodeId)>;

/**
 * @brief A pin whose type changes.
 */
struct PinTypeChange {
    core::PinId pin_id_ = 0;
    bool is_input_ = false;
    core::DataType from_ = 0;
    core::DataType to_ = 0;
};

/**
 * @brief An edit about to be made to a graph. All its parts are considered
 * together, only the final state counts.
 */
struct GraphEdit {
    std::optional<core::Connection> added_;  ///< Its data_type_ is ignored.
    std::set<core::ConnectionId> removed_connections_;
    std::set<core::NodeId> removed_nodes_;  ///< Their connections go too.
    /// Node whose properties change, with all its properties.
    std::optional<core::NodeId> edited_node_;
    core::PropertyMap edited_properties_;
    /// Nodes to resolve again although nothing else changes (copies).
    std::vector<core::NodeId> refreshed_nodes_;
};

/**
 * @brief A connection whose two ends would no longer have the same type.
 */
struct TypeConflict {
    core::ConnectionId connection_ = 0;  ///< 0: the added connection
    core::NodeId node_ = 0;              ///< Node of the pin that changes
    core::NodeId other_ = 0;             ///< Node at the other end
    PinTypeChange change_;
};

/**
 * @brief Pin types after an edit.
 */
struct TypePlan {
    std::vector<core::PinTypeUpdate> updates_;  ///< Pins that change type
    /// The edit must not be made as is when there is any. Those of the edited
    /// node come first.
    std::vector<TypeConflict> conflicts_;

    [[nodiscard]] bool Allowed() const noexcept { return conflicts_.empty(); }

    /// True when the added connection itself links two different types.
    [[nodiscard]] bool RefusesAddedConnection() const noexcept;

    /// The nodes with at least one pin that changes type.
    [[nodiscard]] std::vector<core::NodeId> ChangedNodes() const;
};

/**
 * @brief Works out the pin types after an edit, without touching the graph.
 *
 * The nodes concerned by the edit are resolved again by their module
 * (core::capa::IInputTypedNodeConfiguration). When the type of an output
 * changes, so are the nodes it feeds, and so on. Pins of the other nodes never
 * change: a connection to them must keep its type, or it is a conflict.
 *
 * @param nodes Node list capability of the module (may be null: pins then
 * never change).
 */
[[nodiscard]] TypePlan PlanTypes(const core::Graph &graph,
                                 const core::capa::INodeListCapability *nodes,
                                 const GraphEdit &edit);

/**
 * @brief French message for the conflicts of a plan: which pin cannot change
 * type, and the nodes to unlink first.
 *
 * @param edited_node Node the user is editing: its title is left out.
 */
[[nodiscard]] std::string DescribeConflicts(
    const core::Graph &graph, const std::vector<TypeConflict> &conflicts,
    const TypeNameResolver &type_name, const NodeTitleResolver &node_title,
    std::optional<core::NodeId> edited_node = std::nullopt);

/// The existing connections of the conflicts, each listed once.
[[nodiscard]] std::vector<core::ConnectionId> BlockingConnections(
    const std::vector<TypeConflict> &conflicts);

/**
 * @brief Properties to show in the fields of a node: its own, completed by the
 * module according to what is connected
 * (core::capa::IInputTypedNodeConfiguration::DisplayProperties).
 *
 * @param nodes Node list capability of the module (may be null).
 */
[[nodiscard]] core::PropertyMap DisplayedProperties(
    const core::Graph &graph, const core::capa::INodeListCapability *nodes,
    const core::Node &node);

/**
 * @brief Result of a removal request.
 */
struct RemovalOutcome {
    bool applied_ = false;
    std::string error_;  ///< French message when refused
    /// Connections that prevent the removal (empty when applied).
    std::vector<core::ConnectionId> blocking_connections_;
    /// Nodes left in the graph whose pins changed type.
    std::vector<core::NodeId> retyped_nodes_;
};

/**
 * @brief Removes connections and nodes, and resolves again the nodes that
 * lose an input.
 *
 * Refused as a whole when a node would change the type of an output that is
 * still connected to a pin that cannot follow.
 */
[[nodiscard]] RemovalOutcome RequestRemoval(
    core::Graph &graph, const core::capa::INodeListCapability *nodes,
    const std::vector<core::ConnectionId> &connections,
    const std::vector<core::NodeId> &node_ids,
    const TypeNameResolver &type_name = {},
    const NodeTitleResolver &node_title = {});

/**
 * @brief Resolves again nodes that were just copied: a copy keeps the pin
 * types of its original, but not all its connections.
 *
 * The connections between copies that no longer fit are removed.
 *
 * @param copies The new nodes, only connected to each other.
 *
 * @return How many connections were removed.
 */
std::size_t ResolveCopiedNodes(core::Graph &graph,
                               const core::capa::INodeListCapability *nodes,
                               const std::vector<core::NodeId> &copies);

}  // namespace editor::ui
