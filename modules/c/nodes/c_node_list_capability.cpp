/**
 * @file c_node_list_capability.cpp
 * @brief Implementation of the C module node list capability.
 *
 * @author Created by mathys-f
 * @date Created on 21-09-2026
 *
 * @author Last modified by mathys-f
 * @date Last modified on 29-10-2026
 */

#include "c_node_list_capability.hpp"

#include <algorithm>
#include <any>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

#include "exception/graph_exception/node_exception.hpp"
#include "renderer/renderer.hpp"

namespace c_module {

namespace {

/// Text stored in a property, or the fallback when missing or not a text.
std::string ReadText(const core::PropertyMap &properties, core::PropertyId id,
                     std::string fallback) {
    const auto kProperty = properties.find(id);
    if (kProperty != properties.end()) {
        const auto *text = std::any_cast<std::string>(&kProperty->second.value_);
        if (text != nullptr) {
            return *text;
        }
    }
    return fallback;
}

}  // namespace

CNodeListCapability::CNodeListCapability(core::capa::ITypeListCapability *types_capa)
    : types_capa_(types_capa) {
    for (const auto& name : pending_names_) {
        pending_names_views_.push_back(name);
    }
}

const std::string_view *CNodeListCapability::RegisterNode(core::NodeType node_type) const noexcept {
    if (next_node_index_ >= pending_names_views_.size()) {
        return nullptr;
    }
    
    registered_nodes_.push_back({
        node_type, 
        pending_names_[next_node_index_], 
        pending_descriptions_[next_node_index_],
        pending_categories_[next_node_index_]
    });
    
    const std::string_view *name_ptr = &pending_names_views_[next_node_index_];
    next_node_index_++;
    
    return name_ptr;
}

std::vector<core::capa::NodeMetadata> CNodeListCapability::GetAvailableNodes() const noexcept {
    std::vector<core::capa::NodeMetadata> metadata;
    for (const auto &node : registered_nodes_) {
        metadata.push_back({node.id_, node.name_, node.description_, node.category_});
    }
    return metadata;
}

void CNodeListCapability::InitializePropertyTypes(
    const std::unordered_map<std::string, core::PropertyTypeId> &property_types) {
    property_types_ = property_types;
}

core::DataType CNodeListCapability::GetTypeId(std::string_view name) const {
    if (types_capa_) {
        return types_capa_->TypeId(name);
    }
    return 0; // Fallback
}

std::string CNodeListCapability::NodeName(core::NodeType type) const {
    for (const auto &node : registered_nodes_) {
        if (node.id_ == type) {
            return node.name_;
        }
    }
    return {};
}

core::capa::NodeConfiguration CNodeListCapability::ResolveNodeConfiguration(
    core::NodeType type, const core::PropertyMap &properties) const {
    core::capa::NodeConfiguration config = GetNodeConfiguration(type);
    const std::string kName = NodeName(type);

    const auto kReadType = [this, &properties](std::string fallback) {
        const auto kProperty = properties.find(properties::kType);
        if (kProperty != properties.end()) {
            const auto *kText =
                std::any_cast<std::string>(&kProperty->second.value_);
            if (kText != nullptr && GetTypeId(*kText) != 0 &&
                *kText != "void") {
                return *kText;
            }
        }
        return fallback;
    };

    if (kName == "Variable") {
        const core::DataType kDataType = GetTypeId(kReadType("int"));
        for (auto &pin : config.input_pins_) {
            pin.type_ = kDataType;
        }
        for (auto &pin : config.output_pins_) {
            pin.type_ = kDataType;
        }
        return config;
    }

    if (kName == "Literal") {
        const core::DataType kDataType = GetTypeId(kReadType("int"));
        for (auto &pin : config.output_pins_) {
            pin.type_ = kDataType;
        }
        return config;
    }

    if (kName == "Operator") {
        return ResolveOperator(std::move(config), properties, {});
    }

    if (kName == "FunctionInput") {
        if (config.output_pins_.size() > 1) {
            config.output_pins_[1].type_ = GetTypeId(kReadType("int"));
        }
        return config;
    }

    if (kName == "FunctionOutput") {
        if (config.input_pins_.size() > 1) {
            config.input_pins_[1].type_ = GetTypeId(kReadType("int"));
        }
        return config;
    }

    if (kName == "Print") {
        if (config.input_pins_.size() > 1) {
            config.input_pins_[1].type_ = GetTypeId(kReadType("string"));
        }
        return config;
    }

    return config;
}

std::optional<core::capa::NodeConfiguration>
CNodeListCapability::ResolveConnectedNode(
    core::NodeType type, const core::PropertyMap &properties,
    const std::vector<core::DataType> &connected_types) const {
    if (NodeName(type) != "Operator") {
        return std::nullopt;
    }
    return ResolveOperator(GetNodeConfiguration(type), properties,
                           connected_types);
}

std::string CNodeListCapability::InputRefusalReason(
    core::NodeType type, const core::PropertyMap &properties,
    core::DataType refused) const {
    if (NodeName(type) == "Operator" && refused == GetTypeId("float") &&
        ReadText(properties, properties::kOperator, "+") == "%") {
        return "L'opérateur « % » n'accepte pas « float » : en C, le modulo "
               "n'existe que pour les entiers.";
    }
    return {};
}

core::PropertyMap CNodeListCapability::DisplayProperties(
    core::NodeType type, const core::PropertyMap &properties,
    const std::vector<core::DataType> &connected_types) const {
    const std::string kOp = ReadText(properties, properties::kOperator, "+");
    const bool kIsConnected =
        std::any_of(connected_types.begin(), connected_types.end(),
                    [](core::DataType connected) { return connected != 0; });
    if (types_capa_ == nullptr || !kIsConnected || kOp == "&&" || kOp == "||" ||
        NodeName(type) != "Operator") {
        return properties;
    }

    const auto kConfig = ResolveOperator(GetNodeConfiguration(type), properties,
                                         connected_types);
    const core::DataType kInt = GetTypeId("int");
    const core::DataType kFloat = GetTypeId("float");
    std::string computed = "int";
    for (const auto &pin : kConfig.input_pins_) {
        if (!types_capa_->IsImplicitlyConvertible(pin.type_, kInt)) {
            return properties;  // Strings: nothing is converted.
        }
        if (pin.type_ == kFloat) {
            computed = "float";
        }
    }
    core::PropertyMap displayed = properties;
    displayed[properties::kComputedType] = {properties::kComputedType,
                                            computed};
    return displayed;
}

core::capa::NodeConfiguration CNodeListCapability::ResolveOperator(
    core::capa::NodeConfiguration config, const core::PropertyMap &properties,
    const std::vector<core::DataType> &connected_types) const {
    const core::DataType kInt = GetTypeId("int");
    const core::DataType kFloat = GetTypeId("float");
    const core::DataType kBool = GetTypeId("bool");
    const std::string kOp = ReadText(properties, properties::kOperator, "+");
    const bool kIsLogical = kOp == "&&" || kOp == "||";
    const bool kIsComparison = kOp == "==" || kOp == "!=" || kOp == "<" ||
                               kOp == "<=" || kOp == ">" || kOp == ">=";
    const bool kIntegersOnly = kOp == "%";

    // Type of the operands that are not connected.
    const std::string kTypeName = ReadText(properties, properties::kType, "int");
    core::DataType declared = kTypeName == "void" ? 0 : GetTypeId(kTypeName);
    if (declared == 0) {
        declared = kInt;
    }
    if (kIsLogical) {
        declared = kBool;
    }
    if (kIntegersOnly && declared == kFloat) {
        declared = kInt;
    }
    // Strings and conditions are not computed with: no conversion.
    const bool kIsArithmetic =
        !kIsLogical && types_capa_ != nullptr &&
        types_capa_->IsImplicitlyConvertible(declared, kInt);

    bool has_float = false;
    for (std::size_t index = 0; index < config.input_pins_.size(); ++index) {
        core::DataType &pin_type = config.input_pins_[index].type_;
        pin_type = declared;
        const core::DataType kConnected =
            index < connected_types.size() ? connected_types[index] : 0;
        if (kIsArithmetic && kConnected != 0 &&
            types_capa_->IsImplicitlyConvertible(kConnected, declared) &&
            !(kIntegersOnly && kConnected == kFloat)) {
            pin_type = kConnected;
        }
        has_float = has_float || pin_type == kFloat;
    }

    // Usual arithmetic conversions: float wins, everything else is promoted
    // to int (bool and char included).
    core::DataType result = declared;
    if (kIsLogical || kIsComparison) {
        result = kBool;
    } else if (kIsArithmetic) {
        result = has_float ? kFloat : kInt;
    }
    for (auto &pin : config.output_pins_) {
        pin.type_ = result;
    }
    return config;
}

std::optional<core::capa::NodeConfiguration>
CNodeListCapability::ConfigureNodeForPinType(core::NodeType type,
                                             core::DataType pin_type) const {
    if (types_capa_ == nullptr) {
        return std::nullopt;
    }
    const std::string_view kTypeName = types_capa_->TypeName(pin_type);
    // Retain the existing int picker entries and leave control-flow pins alone.
    if (kTypeName == "int" ||
        std::find(renderer::kValueTypes.begin(), renderer::kValueTypes.end(),
                  kTypeName) == renderer::kValueTypes.end()) {
        return std::nullopt;
    }

    core::PropertyMap properties =
        GetNodeConfiguration(type).default_properties_;
    const auto kType = properties.find(properties::kType);
    if (kType == properties.end()) {
        return std::nullopt;
    }
    const std::string kDefaultType =
        std::any_cast<std::string>(kType->second.value_);
    if (kDefaultType == kTypeName) {
        return std::nullopt;
    }
    kType->second.value_ = std::string(kTypeName);
    if (const auto kValue = properties.find(properties::kValue);
        kValue != properties.end()) {
        kValue->second = renderer::ConvertLiteralValue(kValue->second,
                                                       kDefaultType, kTypeName);
    }
    if (const auto kOperator = properties.find(properties::kOperator);
        kOperator != properties.end() && kTypeName == "bool") {
        kOperator->second.value_ = std::string("&&");
    }

    auto config = ResolveNodeConfiguration(type, properties);
    config.default_properties_ = std::move(properties);
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetNodeConfiguration(core::NodeType type) const {
    std::string name = NodeName(type);
    
    if (name.empty()) {
        throw core::NodeTypeException("Unknown node type requested.");
    }
    
    if (name == "Variable") return GetVariableConfig();
    if (name == "Literal") return GetLiteralConfig();
    if (name == "Operator") return GetOperatorConfig();
    if (name == "Condition") return GetConditionConfig();
    if (name == "Loop") return GetLoopConfig();
    if (name == "Function") return GetFunctionConfig();
    if (name == "FunctionInput") return GetFunctionInputConfig();
    if (name == "FunctionOutput") return GetFunctionOutputConfig();
    if (name == "Print") return GetPrintConfig();
    if (name == "For") return GetForConfig();
    
    throw core::NodeTypeException("Configuration not implemented for node: " + name);
}

core::capa::NodeConfiguration CNodeListCapability::GetVariableConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "in", GetTypeId("int")});
    config.output_pins_.push_back({1, "out", GetTypeId("int")});
    config.default_properties_[properties::kName] = {properties::kName, std::string("variable")};
    config.default_properties_[properties::kType] = {properties::kType, std::string("int")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetLiteralConfig() const {
    core::capa::NodeConfiguration config;
    config.output_pins_.push_back({1, "out", GetTypeId("int")});
    config.default_properties_[properties::kValue] = {properties::kValue, 0.0};
    config.default_properties_[properties::kType] = {properties::kType, std::string("int")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetOperatorConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "left", GetTypeId("int")});
    config.input_pins_.push_back({2, "right", GetTypeId("int")});
    config.output_pins_.push_back({1, "result", GetTypeId("int")});
    config.default_properties_[properties::kOperator] = {properties::kOperator, std::string("+")};
    config.default_properties_[properties::kType] = {properties::kType, std::string("int")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetConditionConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "in", GetTypeId("void")});
    config.input_pins_.push_back({2, "cond", GetTypeId("bool")});
    config.output_pins_.push_back({1, "true", GetTypeId("void")});
    config.output_pins_.push_back({2, "false", GetTypeId("void")});
    config.output_pins_.push_back({3, "out", GetTypeId("void")});
    config.default_properties_[properties::kCondition] = {properties::kCondition, false};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetLoopConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "in", GetTypeId("void")});
    config.input_pins_.push_back({2, "cond", GetTypeId("bool")});
    config.output_pins_.push_back({1, "body", GetTypeId("void")});
    config.output_pins_.push_back({2, "exit", GetTypeId("void")});
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetFunctionConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "in", GetTypeId("void")});
    config.output_pins_.push_back({1, "out", GetTypeId("void")});
    config.default_properties_[properties::kName] = {properties::kName, std::string("my_function")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetFunctionInputConfig() const {
    core::capa::NodeConfiguration config;
    config.output_pins_.push_back({1, "flow", GetTypeId("void")});
    config.output_pins_.push_back({2, "out", GetTypeId("int")});
    config.default_properties_[properties::kName] = {properties::kName, std::string("param")};
    config.default_properties_[properties::kType] = {properties::kType, std::string("int")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetFunctionOutputConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "flow", GetTypeId("void")});
    config.input_pins_.push_back({2, "value", GetTypeId("int")});
    config.default_properties_[properties::kType] = {properties::kType, std::string("int")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetPrintConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "control", GetTypeId("void")});
    config.input_pins_.push_back({2, "value", GetTypeId("string")});
    config.output_pins_.push_back({1, "out", GetTypeId("void")});
    config.default_properties_[properties::kType] = {properties::kType, std::string("string")};
    return config;
}

core::capa::NodeConfiguration CNodeListCapability::GetForConfig() const {
    core::capa::NodeConfiguration config;
    config.input_pins_.push_back({1, "in", GetTypeId("void")});
    config.input_pins_.push_back({2, "init", GetTypeId("int")});
    config.input_pins_.push_back({3, "cond", GetTypeId("bool")});
    config.input_pins_.push_back({4, "step", GetTypeId("int")});
    config.output_pins_.push_back({1, "body", GetTypeId("void")});
    config.output_pins_.push_back({2, "index", GetTypeId("int")});
    config.output_pins_.push_back({3, "exit", GetTypeId("void")});
    config.default_properties_[properties::kName] = {properties::kName, std::string("i")};
    return config;
}

}  // namespace c_module
