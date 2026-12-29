/**
 * @file type_propagation.cpp
 * @brief Works out the pin types an edit of the graph leads to, before making
 * it
 *
 * @author Created by ArthuryanLoheac
 * @date Created on 29-12-2026
 *
 * @author Last modified by ArthuryanLoheac
 * @date Last modified on 29-12-2026
 */

#include "type_propagation.hpp"

#include <algorithm>
#include <deque>
#include <exception>
#include <map>
#include <tuple>
#include <utility>

namespace editor::ui {

namespace {

/// Visits allowed per node. Types settle in a few visits; this only stops a
/// module whose answers never do. What is left unsettled is then a conflict.
constexpr std::size_t kMaxVisitsPerNode = 16;

class Planner {
   public:
    Planner(const core::Graph &graph,
            const core::capa::INodeListCapability *nodes, const GraphEdit &edit)
        : graph_(graph),
          nodes_(nodes),
          connected_nodes_(
              dynamic_cast<const core::capa::IInputTypedNodeConfiguration *>(
                  nodes)),
          edit_(edit) {
        for (const auto &[id, connection] : graph.GetAllConnections()) {
            const bool kRemoved =
                edit.removed_connections_.contains(id) ||
                edit.removed_nodes_.contains(connection.from_node_) ||
                edit.removed_nodes_.contains(connection.to_node_);
            if (kRemoved) {
                Enqueue(connection.to_node_);
            } else {
                connections_.emplace(id, connection);
            }
        }
        if (edit.added_) {
            connections_.emplace(0, *edit.added_);
            Enqueue(edit.added_->to_node_);
        }
        if (edit.edited_node_) {
            Enqueue(*edit.edited_node_);
        }
        for (const core::NodeId kId : edit.refreshed_nodes_) {
            Enqueue(kId);
        }
    }

    TypePlan Run() {
        std::size_t visits =
            kMaxVisitsPerNode * (graph_.GetAllNodes().size() + 1);
        while (!queue_.empty() && visits > 0) {
            --visits;
            const core::NodeId kId = queue_.front();
            queue_.pop_front();
            Resolve(kId);
        }

        TypePlan plan;
        for (const auto &[key, type] : wanted_) {
            const auto &[node, is_output, pin] = key;
            if (type != CurrentType(key)) {
                plan.updates_.push_back({.node_id_ = node,
                                         .pin_id_ = pin,
                                         .is_input_ = !is_output,
                                         .type_ = type});
            }
        }
        CollectConflicts(plan);
        return plan;
    }

   private:
    /// Node, is_output, pin: the inputs of a node come first.
    using PinKey = std::tuple<core::NodeId, bool, core::PinId>;

    void Enqueue(core::NodeId id) {
        if (!edit_.removed_nodes_.contains(id) &&
            std::find(queue_.begin(), queue_.end(), id) == queue_.end()) {
            queue_.push_back(id);
        }
    }

    /// Type of a pin in the graph, 0 when there is no such pin.
    core::DataType CurrentType(const PinKey &key) const {
        const auto &[node_id, is_output, pin_id] = key;
        const core::Node *node = graph_.GetNode(node_id);
        if (node == nullptr) {
            return 0;
        }
        const core::Pin *pin =
            is_output ? node->OutputPin(pin_id) : node->InputPin(pin_id);
        return pin == nullptr ? 0 : pin->type_;
    }

    core::DataType Type(const PinKey &key) const {
        const auto kWanted = wanted_.find(key);
        return kWanted != wanted_.end() ? kWanted->second : CurrentType(key);
    }

    /// Types of the outputs connected to a node, by input pin position.
    std::vector<core::DataType> ConnectedTypes(const core::Node &node) const {
        std::vector<core::DataType> types(node.InputPins().size(), 0);
        for (const auto &[id, connection] : connections_) {
            (void)id;
            if (connection.to_node_ != node.Id()) {
                continue;
            }
            for (std::size_t index = 0; index < types.size(); ++index) {
                if (node.InputPins()[index].id_ == connection.in_pin_) {
                    types[index] = Type(
                        {connection.from_node_, true, connection.out_pin_});
                }
            }
        }
        return types;
    }

    std::optional<core::capa::NodeConfiguration> Configuration(
        const core::Node &node) const {
        const bool kIsEdited = edit_.edited_node_ == node.Id();
        const core::PropertyMap &properties =
            kIsEdited ? edit_.edited_properties_ : node.Properties();
        try {
            if (connected_nodes_ != nullptr) {
                if (auto config = connected_nodes_->ResolveConnectedNode(
                        node.Type(), properties, ConnectedTypes(node))) {
                    return config;
                }
            }
            if (kIsEdited && nodes_ != nullptr) {
                return nodes_->ResolveNodeConfiguration(node.Type(),
                                                        properties);
            }
        } catch (const std::exception &) {
            // Unknown to the module: its pins never change.
        }
        return std::nullopt;
    }

    void Resolve(core::NodeId id) {
        const core::Node *node = graph_.GetNode(id);
        if (node == nullptr) {
            return;
        }
        const auto kConfig = Configuration(*node);
        if (!kConfig) {
            return;
        }
        // Pins are matched by position.
        const auto &inputs = node->InputPins();
        for (std::size_t index = 0;
             index < std::min(inputs.size(), kConfig->input_pins_.size());
             ++index) {
            wanted_[{id, false, inputs[index].id_}] =
                kConfig->input_pins_[index].type_;
        }
        const auto &outputs = node->OutputPins();
        for (std::size_t index = 0;
             index < std::min(outputs.size(), kConfig->output_pins_.size());
             ++index) {
            const PinKey kKey{id, true, outputs[index].id_};
            const core::DataType kNew = kConfig->output_pins_[index].type_;
            if (Type(kKey) == kNew) {
                continue;
            }
            wanted_[kKey] = kNew;
            for (const auto &[connection_id, connection] : connections_) {
                (void)connection_id;
                if (connection.from_node_ == id &&
                    connection.out_pin_ == outputs[index].id_) {
                    Enqueue(connection.to_node_);
                }
            }
        }
    }

    void CollectConflicts(TypePlan &plan) const {
        for (const auto &[id, connection] : connections_) {
            const PinKey kOut{connection.from_node_, true, connection.out_pin_};
            const PinKey kIn{connection.to_node_, false, connection.in_pin_};
            if (Type(kOut) == Type(kIn)) {
                continue;
            }
            const bool kOutChanges = Type(kOut) != CurrentType(kOut);
            const PinKey &changed = kOutChanges ? kOut : kIn;
            plan.conflicts_.push_back({
                .connection_ = id,
                .node_ = std::get<0>(changed),
                .other_ = std::get<0>(kOutChanges ? kIn : kOut),
                .change_ = {.pin_id_ = std::get<2>(changed),
                            .is_input_ = !kOutChanges,
                            .from_ = CurrentType(changed),
                            .to_ = Type(changed)},
            });
        }
        // Edited node first, then inputs before outputs.
        std::stable_sort(
            plan.conflicts_.begin(), plan.conflicts_.end(),
            [this](const TypeConflict &left, const TypeConflict &right) {
                const auto kRank = [this](const TypeConflict &conflict) {
                    return std::pair{edit_.edited_node_ != conflict.node_,
                                     !conflict.change_.is_input_};
                };
                return kRank(left) < kRank(right);
            });
    }

    const core::Graph &graph_;
    const core::capa::INodeListCapability *nodes_;
    const core::capa::IInputTypedNodeConfiguration *connected_nodes_;
    const GraphEdit &edit_;
    /// Connections after the edit, by id (0: the added one).
    std::map<core::ConnectionId, core::Connection> connections_;
    std::map<PinKey, core::DataType> wanted_;
    std::deque<core::NodeId> queue_;
};

std::string PinName(const core::Graph &graph, const TypeConflict &conflict) {
    const core::Node *node = graph.GetNode(conflict.node_);
    const core::PinId kId = conflict.change_.pin_id_;
    const core::Pin *pin = node == nullptr              ? nullptr
                           : conflict.change_.is_input_ ? node->InputPin(kId)
                                                        : node->OutputPin(kId);
    return pin == nullptr ? std::string{"?"} : pin->name_;
}

}  // namespace

bool TypePlan::RefusesAddedConnection() const noexcept {
    return std::any_of(
        conflicts_.begin(), conflicts_.end(),
        [](const TypeConflict &conflict) { return conflict.connection_ == 0; });
}

std::vector<core::NodeId> TypePlan::ChangedNodes() const {
    std::vector<core::NodeId> nodes;
    for (const core::PinTypeUpdate &update : updates_) {
        // Updates are sorted by node.
        if (nodes.empty() || nodes.back() != update.node_id_) {
            nodes.push_back(update.node_id_);
        }
    }
    return nodes;
}

TypePlan PlanTypes(const core::Graph &graph,
                   const core::capa::INodeListCapability *nodes,
                   const GraphEdit &edit) {
    return Planner(graph, nodes, edit).Run();
}

std::string DescribeConflicts(const core::Graph &graph,
                              const std::vector<TypeConflict> &conflicts,
                              const TypeNameResolver &type_name,
                              const NodeTitleResolver &node_title,
                              std::optional<core::NodeId> edited_node) {
    if (conflicts.empty()) {
        return {};
    }
    const auto kType = [&type_name](core::DataType type) {
        std::string name = type_name ? type_name(type) : std::string{};
        return name.empty() ? "type " + std::to_string(type) : name;
    };
    const auto kTitle = [&node_title](core::NodeId id) {
        return "« " +
               (node_title ? node_title(id) : "node " + std::to_string(id)) +
               " »";
    };

    std::vector<core::NodeId> others;
    for (const TypeConflict &conflict : conflicts) {
        if (std::find(others.begin(), others.end(), conflict.other_) ==
            others.end()) {
            others.push_back(conflict.other_);
        }
    }
    std::string names;
    for (const core::NodeId kOther : others) {
        names += (names.empty() ? "" : ", ") + kTitle(kOther);
    }

    const TypeConflict &first = conflicts.front();
    const std::string kOwner =
        edited_node == first.node_ ? "" : " de " + kTitle(first.node_);
    return std::string{"Impossible de passer "} +
           (first.change_.is_input_ ? "l'entrée" : "la sortie") + " « " +
           PinName(graph, first) + " »" + kOwner + " de " +
           kType(first.change_.from_) + " à " + kType(first.change_.to_) +
           " : elle est reliée à " + names + ". Supprimez d'abord " +
           (conflicts.size() > 1 ? "ces liaisons." : "cette liaison.");
}

std::vector<core::ConnectionId> BlockingConnections(
    const std::vector<TypeConflict> &conflicts) {
    std::vector<core::ConnectionId> connections;
    for (const TypeConflict &conflict : conflicts) {
        if (conflict.connection_ != 0) {
            connections.push_back(conflict.connection_);
        }
    }
    return connections;
}

core::PropertyMap DisplayedProperties(
    const core::Graph &graph, const core::capa::INodeListCapability *nodes,
    const core::Node &node) {
    const auto *typed_nodes =
        dynamic_cast<const core::capa::IInputTypedNodeConfiguration *>(nodes);
    if (typed_nodes == nullptr) {
        return node.Properties();
    }
    std::vector<core::DataType> connected(node.InputPins().size(), 0);
    for (const auto &[id, connection] : graph.GetAllConnections()) {
        (void)id;
        if (connection.to_node_ != node.Id()) {
            continue;
        }
        for (std::size_t index = 0; index < connected.size(); ++index) {
            if (node.InputPins()[index].id_ == connection.in_pin_) {
                connected[index] = connection.data_type_;
            }
        }
    }
    try {
        return typed_nodes->DisplayProperties(node.Type(), node.Properties(),
                                              connected);
    } catch (const std::exception &) {
        return node.Properties();  // Unknown to the module.
    }
}

RemovalOutcome RequestRemoval(
    core::Graph &graph, const core::capa::INodeListCapability *nodes,
    const std::vector<core::ConnectionId> &connections,
    const std::vector<core::NodeId> &node_ids,
    const TypeNameResolver &type_name, const NodeTitleResolver &node_title) {
    GraphEdit edit;
    edit.removed_connections_.insert(connections.begin(), connections.end());
    edit.removed_nodes_.insert(node_ids.begin(), node_ids.end());
    const TypePlan kPlan = PlanTypes(graph, nodes, edit);

    RemovalOutcome outcome;
    if (!kPlan.Allowed()) {
        outcome.error_ =
            "Suppression refusée. " +
            DescribeConflicts(graph, kPlan.conflicts_, type_name, node_title);
        outcome.blocking_connections_ = BlockingConnections(kPlan.conflicts_);
        return outcome;
    }
    for (const core::ConnectionId kId : connections) {
        graph.Disconnect(kId);
    }
    // Graph::RemoveNode also removes every connection of the node.
    for (const core::NodeId kId : node_ids) {
        graph.RemoveNode(kId);
    }
    graph.SetPinTypes(kPlan.updates_);
    outcome.retyped_nodes_ = kPlan.ChangedNodes();
    outcome.applied_ = true;
    return outcome;
}

std::size_t ResolveCopiedNodes(core::Graph &graph,
                               const core::capa::INodeListCapability *nodes,
                               const std::vector<core::NodeId> &copies) {
    GraphEdit edit;
    edit.refreshed_nodes_ = copies;
    // Each round removes at least one connection.
    while (true) {
        const TypePlan kPlan = PlanTypes(graph, nodes, edit);
        if (kPlan.Allowed()) {
            for (const core::ConnectionId kId : edit.removed_connections_) {
                graph.Disconnect(kId);
            }
            graph.SetPinTypes(kPlan.updates_);
            return edit.removed_connections_.size();
        }
        for (const core::ConnectionId kId :
             BlockingConnections(kPlan.conflicts_)) {
            edit.removed_connections_.insert(kId);
        }
    }
}

}  // namespace editor::ui
