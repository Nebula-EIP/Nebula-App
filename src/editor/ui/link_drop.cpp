/**
 * @file link_drop.cpp
 * @brief Implementation of the link drop helpers.
 *
 * @author Created by ArthuryanLoheac
 * @date Created on 24-10-2026
 */

#include "link_drop.hpp"

#include <cstddef>
#include <exception>
#include <string>
#include <utility>

namespace editor::ui {

namespace {

/// Between the node name and the pin name in a label. The picker draws with
/// raylib's default font, which only has ASCII and Latin-1 glyphs.
constexpr const char *kPinSeparator = " » ";

HitPart PartOf(bool is_input) noexcept {
    return is_input ? HitPart::kInputPin : HitPart::kOutputPin;
}

std::string TypeText(core::DataType type, const TypeNameResolver &type_name) {
    std::string name = type_name ? type_name(type) : std::string{};
    return name.empty() ? "type " + std::to_string(type) : name;
}

}  // namespace

std::optional<DraggedPin> FindDraggedPin(const core::Graph &graph,
                                         const core::NodeCatalog &catalog,
                                         const HitResult &pin) {
    const core::Node *node = graph.GetNode(pin.node_id_);
    if (node == nullptr) {
        return std::nullopt;
    }
    const core::Pin *found =
        pin.part_ == HitPart::kInputPin    ? node->InputPin(pin.pin_id_)
        : pin.part_ == HitPart::kOutputPin ? node->OutputPin(pin.pin_id_)
                                           : nullptr;
    const std::optional<core::NodeDescriptor> kDescriptor =
        catalog.GetNode(node->Type());
    if (found == nullptr || !kDescriptor) {
        return std::nullopt;
    }
    return DraggedPin{.pin_ = pin,
                      .type_ = found->type_,
                      .module_id_ = kDescriptor->module_id_};
}

std::vector<NodePickerEntry> LinkDropEntries(
    const core::NodeCatalog &catalog, const DraggedPin &dragged,
    const std::function<std::string(core::ModuleId)> &module_name,
    const TypeNameResolver &type_name,
    const core::capa::INodeListCapability *nodes) {
    const auto *configurations =
        dynamic_cast<const core::capa::IPinTypeNodeConfiguration *>(nodes);
    const PinEnd kStart{.node_ = dragged.pin_.node_id_,
                        .part_ = dragged.pin_.part_,
                        .type_ = dragged.type_};

    std::vector<NodePickerEntry> entries;
    for (const core::NodeDescriptor &node : catalog.GetNodes()) {
        if (node.module_id_ != dragged.module_id_) {
            continue;
        }
        std::optional<core::capa::NodeConfiguration> config;
        if (configurations != nullptr) {
            try {
                config = configurations->ConfigureNodeForPinType(node.id_,
                                                                 dragged.type_);
            } catch (const std::exception &) {
                // The catalog still provides the default pins.
            }
        }

        const auto kAddPin = [&](const std::string &name, core::DataType type,
                                 bool is_input, std::size_t index) {
            const PinEnd kEnd{.node_ = std::nullopt,
                              .part_ = PartOf(is_input),
                              .type_ = type};
            if (CheckConnectionRule(kStart, kEnd) != ConnectionRule::kAllowed) {
                return;
            }

            entries.push_back({
                .type_ = node.id_,
                .name_ = node.name_ + kPinSeparator + name + " (" +
                         TypeText(type, type_name) + ")",
                .module_ =
                    module_name ? module_name(node.module_id_) : std::string{},
                .category_ = node.category_,
                .pin_ = PickerPin{.is_input_ = is_input,
                                  .index_ = index,
                                  .name_ = name,
                                  .type_ = type},
                .search_names_ = {node.name_, name},
                .configuration_ = config,
            });
        };

        if (config) {
            const bool kNeedsInput = dragged.pin_.part_ == HitPart::kOutputPin;
            const auto &pins =
                kNeedsInput ? config->input_pins_ : config->output_pins_;
            for (std::size_t index = 0; index < pins.size(); ++index) {
                kAddPin(pins[index].name_, pins[index].type_, kNeedsInput,
                        index);
            }
        } else {
            std::size_t input_index = 0;
            std::size_t output_index = 0;
            for (const core::NodePinDescriptor &pin : node.pins_) {
                const std::size_t kIndex =
                    pin.is_input_ ? input_index++ : output_index++;
                kAddPin(pin.name_, pin.type_, pin.is_input_, kIndex);
            }
        }
    }
    return entries;
}

std::optional<HitResult> ResolvePickerPin(const core::Node &node,
                                          const PickerPin &pin) {
    const std::vector<core::Pin> &pins =
        pin.is_input_ ? node.InputPins() : node.OutputPins();
    if (pin.index_ >= pins.size()) {
        return std::nullopt;
    }
    const core::Pin &found = pins[pin.index_];
    if (found.name_ != pin.name_ || found.type_ != pin.type_) {
        return std::nullopt;
    }
    return HitResult{.node_id_ = node.Id(),
                     .pin_id_ = found.id_,
                     .part_ = PartOf(pin.is_input_)};
}

ConnectionOutcome LinkNewNode(core::Graph &graph, const HitResult &dragged,
                              core::NodeId new_node, const PickerPin &pin,
                              const TypeNameResolver &type_name,
                              const core::capa::INodeListCapability *nodes,
                              const NodeTitleResolver &node_title) {
    ConnectionOutcome outcome;
    const core::Node *node = graph.GetNode(new_node);
    const std::optional<HitResult> kTarget =
        node != nullptr ? ResolvePickerPin(*node, pin) : std::nullopt;
    if (!kTarget) {
        outcome.error_ = "Connexion impossible : la broche « " + pin.name_ +
                         " » est introuvable sur le nouveau node.";
    } else {
        // Same order as a manual drag: from the dragged pin to the new one.
        outcome = RequestConnection(graph, dragged, *kTarget, type_name, nodes,
                                    node_title);
        if (outcome.Succeeded()) {
            return outcome;
        }
        if (outcome.error_.empty()) {
            outcome.error_ = "Connexion impossible.";
        }
    }
    outcome.faulty_pin_ = dragged;
    graph.RemoveNode(new_node);
    return outcome;
}

}  // namespace editor::ui
