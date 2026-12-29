/**
 * @file property_change.hpp
 * @brief Applies the property changes made in a node's fields to the graph.
 *
 * @author Created by ArthuryanLoheac
 * @date Created on 11-10-2026
 *
 * @author Last modified by ArthuryanLoheac
 * @date Last modified on 11-10-2026
 */

#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "core/graph/graph.hpp"
#include "core/modules/capabilities/node_list_capability.hpp"
#include "type_propagation.hpp"

namespace editor::ui {

/**
 * @brief Result of a property change request.
 *
 */
struct PropertyChangeOutcome {
    bool applied_ = false;
    /// Applied (or refused) changes of the pins of the edited node
    std::vector<PinTypeChange> pin_changes_;
    /// Nodes whose pins changed type, further nodes included (when applied).
    std::vector<core::NodeId> retyped_nodes_;
    /**
     * @brief Connections that prevent the change (empty when applied).
     *
     */
    std::vector<core::ConnectionId> blocking_connections_;
    /**
     * @brief Connected pin that cannot change type, when refused.
     *
     */
    std::optional<PinTypeChange> blocked_pin_;
    core::NodeId blocked_node_ = 0;  ///< Node of blocked_pin_
    std::string error_;              ///< French message when refused
};

/**
 * @brief Applies new property values to a node of the graph.
 *
 * The node list capability tells which pin types the new properties give
 * (a literal switched to float outputs a float). The nodes that adapt to
 * their inputs follow. A connection never links two different types: if one
 * would, the whole change is refused, nothing is modified, and the outcome
 * lists the connections to remove first.
 *
 * @param graph The graph holding the node.
 * @param nodes Node list capability of the node's module (may be null: pins
 * then never change).
 * @param node_id The edited node.
 * @param changes Properties to set, applied together.
 * @param type_name Name of a data type, for the messages.
 * @param node_title Title of a node, for the messages.
 */
PropertyChangeOutcome ApplyPropertyChange(
    core::Graph &graph, const core::capa::INodeListCapability *nodes,
    core::NodeId node_id, const core::PropertyMap &changes,
    const std::function<std::string(core::DataType)> &type_name,
    const std::function<std::string(core::NodeId)> &node_title);

}  // namespace editor::ui
