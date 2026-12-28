/**
 * @file property_change.cpp
 * @brief Applies the property changes made in a node's fields to the graph.
 *
 * @author Created by ArthuryanLoheac
 * @date Created on 11-10-2026
 *
 * @author Last modified by ArthuryanLoheac
 * @date Last modified on 11-10-2026
 */

#include "property_change.hpp"

#include <string>
#include <utility>

namespace editor::ui {

PropertyChangeOutcome ApplyPropertyChange(
    core::Graph &graph, const core::capa::INodeListCapability *nodes,
    core::NodeId node_id, const core::PropertyMap &changes,
    const std::function<std::string(core::DataType)> &type_name,
    const std::function<std::string(core::NodeId)> &node_title) {
    PropertyChangeOutcome outcome;
    core::Node *node = graph.GetNode(node_id);
    if (node == nullptr) {
        outcome.error_ = "Ce nœud n'existe plus.";
        return outcome;
    }
    if (changes.empty()) {
        outcome.applied_ = true;
        return outcome;
    }

    core::PropertyMap wanted = node->Properties();
    for (const auto &[id, property] : changes) {
        wanted.insert_or_assign(id, property);
    }

    GraphEdit edit;
    edit.edited_node_ = node_id;
    edit.edited_properties_ = std::move(wanted);
    const TypePlan kPlan = PlanTypes(graph, nodes, edit);

    for (const core::PinTypeUpdate &update : kPlan.updates_) {
        if (update.node_id_ == node_id) {
            const core::Pin *pin = update.is_input_
                                       ? node->InputPin(update.pin_id_)
                                       : node->OutputPin(update.pin_id_);
            outcome.pin_changes_.push_back({.pin_id_ = update.pin_id_,
                                            .is_input_ = update.is_input_,
                                            .from_ = pin->type_,
                                            .to_ = update.type_});
        }
    }

    if (!kPlan.Allowed()) {
        const TypeConflict &first = kPlan.conflicts_.front();
        outcome.blocked_node_ = first.node_;
        outcome.blocked_pin_ = first.change_;
        outcome.blocking_connections_ = BlockingConnections(kPlan.conflicts_);
        outcome.error_ = DescribeConflicts(graph, kPlan.conflicts_, type_name,
                                           node_title, node_id);
        // The module may know better why (float operands and "%").
        const auto *typed_nodes =
            dynamic_cast<const core::capa::IInputTypedNodeConfiguration *>(
                nodes);
        if (typed_nodes != nullptr && first.node_ == node_id &&
            first.change_.is_input_) {
            const std::string kReason = typed_nodes->InputRefusalReason(
                node->Type(), edit.edited_properties_, first.change_.from_);
            if (!kReason.empty()) {
                outcome.error_ = kReason + " " + outcome.error_;
            }
        }
        return outcome;
    }

    graph.SetPinTypes(kPlan.updates_);
    for (const auto &[id, property] : changes) {
        node->SetProperty(id, property);
    }
    outcome.retyped_nodes_ = kPlan.ChangedNodes();
    outcome.applied_ = true;
    return outcome;
}

}  // namespace editor::ui
