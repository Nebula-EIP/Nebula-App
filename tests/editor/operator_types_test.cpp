/**
 * @file operator_types_test.cpp
 * @brief Mixed int/float operands of the C module's Operator node, through the
 * requests the editor makes
 *
 * @author Created by ArthuryanLoheac
 * @date Created on 29-12-2026
 *
 * @author Last modified by ArthuryanLoheac
 * @date Last modified on 29-12-2026
 */

#include <gtest/gtest.h>

#include <algorithm>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "graph/graph.hpp"
#include "modules/capabilities/type_list_capability.hpp"
#include "nodes/c_node_list_capability.hpp"
#include "ui/connection_request.hpp"
#include "ui/node_clipboard.hpp"
#include "ui/property_change.hpp"
#include "ui/type_propagation.hpp"
#include "validation/c_validation_capability.hpp"

// The module's own type list, conversions included.
core::capa::TypeListCapability *CreateTypeListCapa();

namespace {

namespace properties = c_module::properties;
using editor::ui::ConnectionOutcome;
using editor::ui::HitPart;
using editor::ui::HitResult;

constexpr core::NodeType kVariable = 1;
constexpr core::NodeType kLiteral = 2;
constexpr core::NodeType kOperator = 3;
constexpr core::NodeType kCondition = 4;
constexpr core::NodeType kPrint = 9;

class OperatorTypesTest : public ::testing::Test {
   protected:
    void SetUp() override {
        types_.reset(CreateTypeListCapa());
        core::DataType type = 1;
        while (types_->RegisterType(type) != nullptr) {
            ++type;
        }
        nodes_ = std::make_unique<c_module::CNodeListCapability>(types_.get());
        core::NodeType node = 1;
        while (nodes_->RegisterNode(node) != nullptr) {
            ++node;
        }
    }

    /// Creates a node whose type property is `type`.
    core::NodeId Create(core::NodeType node_type, const std::string &type = "",
                        const std::string &op = "") {
        core::PropertyMap values =
            nodes_->GetNodeConfiguration(node_type).default_properties_;
        if (!type.empty()) {
            values[properties::kType] = {properties::kType, type};
        }
        if (!op.empty()) {
            values[properties::kOperator] = {properties::kOperator, op};
        }
        const auto kConfig =
            nodes_->ResolveNodeConfiguration(node_type, values);
        core::Node &node = graph_.CreateNode(node_type);
        for (const auto &pin : kConfig.input_pins_) {
            graph_.AddInputPin(node.Id(), pin.name_, pin.type_);
        }
        for (const auto &pin : kConfig.output_pins_) {
            graph_.AddOutputPin(node.Id(), pin.name_, pin.type_);
        }
        for (const auto &[id, property] : values) {
            node.SetProperty(id, property);
        }
        return node.Id();
    }

    core::NodeId CreateOperator(const std::string &op) {
        return Create(kOperator, "", op);
    }

    std::string InputType(core::NodeId node, std::size_t index) const {
        return Name(graph_.GetNode(node)->InputPins().at(index).type_);
    }

    std::string OutputType(core::NodeId node) const {
        return Name(graph_.GetNode(node)->OutputPins().at(0).type_);
    }

    std::string Name(core::DataType type) const {
        return std::string(types_->TypeName(type));
    }

    /// Links the first output of a node to an input of another.
    ConnectionOutcome Link(core::NodeId from, core::NodeId to,
                           std::size_t input) {
        const HitResult kOut{
            .node_id_ = from,
            .pin_id_ = graph_.GetNode(from)->OutputPins().at(0).id_,
            .part_ = HitPart::kOutputPin};
        const HitResult kIn{
            .node_id_ = to,
            .pin_id_ = graph_.GetNode(to)->InputPins().at(input).id_,
            .part_ = HitPart::kInputPin};
        return editor::ui::RequestConnection(graph_, kOut, kIn, TypeNames(),
                                             nodes_.get(), Titles());
    }

    core::ConnectionId MustLink(core::NodeId from, core::NodeId to,
                                std::size_t input) {
        const ConnectionOutcome kOutcome = Link(from, to, input);
        EXPECT_TRUE(kOutcome.Succeeded()) << kOutcome.error_;
        return kOutcome.connection_.value_or(0);
    }

    editor::ui::RemovalOutcome Remove(
        const std::vector<core::ConnectionId> &connections,
        const std::vector<core::NodeId> &node_ids = {}) {
        return editor::ui::RequestRemoval(graph_, nodes_.get(), connections,
                                          node_ids, TypeNames(), Titles());
    }

    editor::ui::PropertyChangeOutcome Set(core::NodeId node,
                                          core::PropertyId id,
                                          const std::string &value) {
        return editor::ui::ApplyPropertyChange(graph_, nodes_.get(), node,
                                               {{id, {id, value}}}, TypeNames(),
                                               Titles());
    }

    editor::ui::TypeNameResolver TypeNames() const {
        return [this](core::DataType type) { return Name(type); };
    }

    editor::ui::NodeTitleResolver Titles() const {
        return [this](core::NodeId id) {
            const core::NodeType kType = graph_.GetNode(id)->Type();
            for (const auto &node : nodes_->GetAvailableNodes()) {
                if (node.type_ == kType) {
                    return node.name_;
                }
            }
            return std::string{"?"};
        };
    }

    /// Both ends of every connection, and the connection, share one type.
    void ExpectConsistent() const { ExpectConsistent(graph_); }

    static void ExpectConsistent(const core::Graph &graph) {
        for (const auto &[id, link] : graph.GetAllConnections()) {
            const core::Pin *out =
                graph.GetNode(link.from_node_)->OutputPin(link.out_pin_);
            const core::Pin *in =
                graph.GetNode(link.to_node_)->InputPin(link.in_pin_);
            ASSERT_NE(out, nullptr);
            ASSERT_NE(in, nullptr);
            EXPECT_EQ(out->type_, in->type_) << "connection " << id;
            EXPECT_EQ(out->type_, link.data_type_) << "connection " << id;
        }
    }

    std::vector<std::string> ValidationErrors() const {
        c_module::CValidationCapability validator;
        std::unordered_map<core::DataType, std::string> types;
        for (const auto &type : types_->Types()) {
            types[type.id_] = std::string(type.name_);
        }
        std::unordered_map<core::NodeType, std::string> node_types;
        for (const auto &node : nodes_->GetAvailableNodes()) {
            node_types[node.type_] = node.name_;
        }
        validator.InitializeTypes(types);
        validator.InitializeNodeTypes(node_types);
        std::vector<std::string> errors;
        for (const auto &error : validator.Validate(graph_).errors_) {
            errors.push_back(error.message_);
        }
        return errors;
    }

    std::unique_ptr<core::capa::TypeListCapability> types_;
    std::unique_ptr<c_module::CNodeListCapability> nodes_;
    core::Graph graph_;
};

// ---------------------------------------------------------------------------
// Every operand pair, for every operator

using Operands = std::tuple<std::string, std::string, std::string>;

class OperatorMatrixTest : public OperatorTypesTest,
                           public ::testing::WithParamInterface<Operands> {};

TEST_P(OperatorMatrixTest, FollowsTheUsualArithmeticConversions) {
    const auto &[op, left, right] = GetParam();
    const bool kHasFloat = left == "float" || right == "float";
    const bool kIsComparison = op.find_first_of("=<>") != std::string::npos;
    const core::NodeId kOp = CreateOperator(op);
    const core::NodeId kLeft = Create(kLiteral, left);
    const core::NodeId kRight = Create(kLiteral, right);

    if (op == "%" && kHasFloat) {
        const auto kFirst = Link(kLeft, kOp, 0);
        const auto kSecond = Link(kRight, kOp, 1);
        EXPECT_EQ(kFirst.Succeeded(), left != "float");
        EXPECT_EQ(kSecond.Succeeded(), right != "float");
        const auto &refused = left == "float" ? kFirst : kSecond;
        EXPECT_NE(refused.error_.find("modulo"), std::string::npos);
        EXPECT_EQ(OutputType(kOp), "int");
        ExpectConsistent();
        return;
    }

    const core::ConnectionId kLeftLink = MustLink(kLeft, kOp, 0);
    const core::ConnectionId kRightLink = MustLink(kRight, kOp, 1);
    const auto kResult = [&](bool has_float) -> std::string {
        if (kIsComparison) return "bool";
        return has_float ? "float" : "int";
    };
    EXPECT_EQ(InputType(kOp, 0), left);
    EXPECT_EQ(InputType(kOp, 1), right);
    EXPECT_EQ(OutputType(kOp), kResult(kHasFloat));
    ExpectConsistent();
    for (const std::string &error : ValidationErrors()) {
        // Literals are 0: only the division by zero may be reported.
        EXPECT_NE(error.find("zero"), std::string::npos) << error;
    }

    // Back to the default, one input at a time.
    ASSERT_TRUE(Remove({kLeftLink}).applied_);
    EXPECT_EQ(InputType(kOp, 0), "int");
    EXPECT_EQ(OutputType(kOp), kResult(right == "float"));
    ASSERT_TRUE(Remove({kRightLink}).applied_);
    EXPECT_EQ(OutputType(kOp), kResult(false));
}

INSTANTIATE_TEST_SUITE_P(
    AllOperators, OperatorMatrixTest,
    ::testing::Combine(::testing::Values("+", "-", "*", "/", "%",
                                         "==", "!=", "<", "<=", ">", ">="),
                       ::testing::Values("int", "float"),
                       ::testing::Values("int", "float")));

// ---------------------------------------------------------------------------
// Accepted types

TEST_F(OperatorTypesTest, StartsAsInt) {
    const core::NodeId kOp = CreateOperator("+");
    EXPECT_EQ(InputType(kOp, 0), "int");
    EXPECT_EQ(InputType(kOp, 1), "int");
    EXPECT_EQ(OutputType(kOp), "int");
}

TEST_F(OperatorTypesTest, BoolAndCharArePromotedToInt) {
    const core::NodeId kOp = CreateOperator("+");
    MustLink(Create(kLiteral, "char"), kOp, 0);
    MustLink(Create(kLiteral, "bool"), kOp, 1);
    EXPECT_EQ(InputType(kOp, 0), "char");
    EXPECT_EQ(InputType(kOp, 1), "bool");
    EXPECT_EQ(OutputType(kOp), "int");
    for (const std::string &error : ValidationErrors()) {
        // The default literal value is a number, not a char or a bool.
        EXPECT_EQ(error.find("Incompatible pin types"), std::string::npos)
            << error;
    }

    MustLink(Create(kLiteral, "float"), kOp, 1);
    EXPECT_EQ(OutputType(kOp), "float");
    ExpectConsistent();
}

TEST_F(OperatorTypesTest, NonNumericTypesAreRefused) {
    const core::NodeId kOp = CreateOperator("+");
    const auto kString = Link(Create(kLiteral, "string"), kOp, 0);
    EXPECT_FALSE(kString.Succeeded());
    EXPECT_EQ(kString.error_,
              "Types incompatibles : la sortie « string » ne peut pas aller "
              "dans l'entrée « int ».");
    EXPECT_FALSE(Link(Create(kCondition), kOp, 0).Succeeded());  // void
    EXPECT_TRUE(graph_.GetAllConnections().empty());
    EXPECT_EQ(OutputType(kOp), "int");
}

TEST_F(OperatorTypesTest, LogicalAndStringOperatorsStayStrict) {
    const core::NodeId kAnd = CreateOperator("&&");
    EXPECT_FALSE(Link(Create(kLiteral, "int"), kAnd, 0).Succeeded());
    EXPECT_TRUE(Link(Create(kLiteral, "bool"), kAnd, 0).Succeeded());

    const core::NodeId kConcat = Create(kOperator, "string");
    EXPECT_FALSE(Link(Create(kLiteral, "int"), kConcat, 0).Succeeded());
    EXPECT_TRUE(Link(Create(kLiteral, "string"), kConcat, 0).Succeeded());
    EXPECT_EQ(OutputType(kConcat), "string");
}

TEST_F(OperatorTypesTest, OtherNodesStillNeedTheSameType) {
    const core::NodeId kFloat = Create(kLiteral, "float");
    EXPECT_FALSE(Link(kFloat, Create(kVariable, "int"), 0).Succeeded());
    EXPECT_FALSE(Link(kFloat, Create(kPrint, "int"), 1).Succeeded());
    EXPECT_FALSE(
        Link(Create(kLiteral, "int"), Create(kCondition), 1).Succeeded());
    EXPECT_TRUE(Link(kFloat, Create(kVariable, "float"), 0).Succeeded());
}

TEST_F(OperatorTypesTest, TheTypeFieldOnlyDrivesFreeOperands) {
    const core::NodeId kOp = Create(kOperator, "float");
    MustLink(Create(kLiteral, "int"), kOp, 0);
    EXPECT_EQ(InputType(kOp, 1), "float");
    EXPECT_EQ(OutputType(kOp), "float");
    MustLink(Create(kLiteral, "int"), kOp, 1);
    EXPECT_EQ(OutputType(kOp), "int");
}

TEST_F(OperatorTypesTest, TheTypeFieldShowsTheComputedType) {
    // Empty: the field shows the stored type and can be edited.
    const auto kComputed = [this](core::NodeId id) -> std::string {
        const auto kShown = editor::ui::DisplayedProperties(
            graph_, nodes_.get(), *graph_.GetNode(id));
        const auto kValue = kShown.find(properties::kComputedType);
        return kValue == kShown.end()
                   ? ""
                   : std::any_cast<std::string>(kValue->second.value_);
    };
    const core::NodeId kOp = CreateOperator("+");
    EXPECT_EQ(kComputed(kOp), "");

    const core::ConnectionId kLink =
        MustLink(Create(kLiteral, "float"), kOp, 0);
    EXPECT_EQ(kComputed(kOp), "float");
    // Only the display changes.
    EXPECT_FALSE(
        graph_.GetNode(kOp)->Properties().contains(properties::kComputedType));
    EXPECT_EQ(std::any_cast<std::string>(
                  graph_.GetNode(kOp)->GetProperty(properties::kType)->value_),
              "int");

    ASSERT_TRUE(Remove({kLink}).applied_);
    EXPECT_EQ(kComputed(kOp), "");
    MustLink(Create(kLiteral, "char"), kOp, 0);
    EXPECT_EQ(kComputed(kOp), "int");

    // A comparison computes in float too, even if its result is a bool.
    const core::NodeId kLess = CreateOperator("<");
    MustLink(Create(kLiteral, "float"), kLess, 1);
    EXPECT_EQ(kComputed(kLess), "float");

    const core::NodeId kAnd = CreateOperator("&&");
    MustLink(Create(kLiteral, "bool"), kAnd, 0);
    EXPECT_EQ(kComputed(kAnd), "");
    const core::NodeId kConcat = Create(kOperator, "string");
    MustLink(Create(kLiteral, "string"), kConcat, 0);
    EXPECT_EQ(kComputed(kConcat), "");
}

// ---------------------------------------------------------------------------
// Links, replacements, chains

TEST_F(OperatorTypesTest, ReplacingAnOperandResolvesAgain) {
    const core::NodeId kOp = CreateOperator("*");
    const core::ConnectionId kOld = MustLink(Create(kLiteral, "float"), kOp, 0);
    EXPECT_EQ(OutputType(kOp), "float");

    const auto kOutcome = Link(Create(kLiteral, "int"), kOp, 0);
    ASSERT_TRUE(kOutcome.Succeeded());
    EXPECT_EQ(kOutcome.replaced_, std::vector<core::ConnectionId>{kOld});
    EXPECT_EQ(kOutcome.retyped_nodes_, std::vector<core::NodeId>{kOp});
    EXPECT_EQ(OutputType(kOp), "int");
    ExpectConsistent();
}

TEST_F(OperatorTypesTest, DrawingTheSameLinkAgainKeepsIt) {
    const core::NodeId kOp = CreateOperator("+");
    const core::NodeId kSource = Create(kLiteral, "float");
    const core::ConnectionId kLink = MustLink(kSource, kOp, 0);
    const auto kAgain = Link(kSource, kOp, 0);
    EXPECT_EQ(kAgain.connection_, kLink);
    EXPECT_TRUE(kAgain.replaced_.empty());
}

TEST_F(OperatorTypesTest, TheTypeFollowsAChainOfOperators) {
    const core::NodeId kFirst = CreateOperator("+");
    const core::NodeId kSecond = CreateOperator("*");
    const core::NodeId kCompare = CreateOperator("<");
    MustLink(kFirst, kSecond, 0);
    MustLink(kSecond, kCompare, 1);
    const core::NodeId kCondNode = Create(kCondition);
    MustLink(kCompare, kCondNode, 1);

    const core::ConnectionId kLink =
        MustLink(Create(kLiteral, "float"), kFirst, 1);
    EXPECT_EQ(OutputType(kFirst), "float");
    EXPECT_EQ(InputType(kSecond, 0), "float");
    EXPECT_EQ(OutputType(kSecond), "float");
    EXPECT_EQ(InputType(kCompare, 1), "float");
    EXPECT_EQ(OutputType(kCompare), "bool");  // The condition is not affected.
    ExpectConsistent();

    ASSERT_TRUE(Remove({kLink}).applied_);
    EXPECT_EQ(OutputType(kSecond), "int");
    EXPECT_EQ(InputType(kCompare, 1), "int");
    ExpectConsistent();
}

TEST_F(OperatorTypesTest, DeletingASourceNodeResolvesAgain) {
    const core::NodeId kOp = CreateOperator("+");
    const core::NodeId kSource = Create(kLiteral, "float");
    MustLink(kSource, kOp, 0);
    const auto kOutcome = Remove({}, {kSource});
    ASSERT_TRUE(kOutcome.applied_);
    EXPECT_EQ(kOutcome.retyped_nodes_, std::vector<core::NodeId>{kOp});
    EXPECT_FALSE(graph_.HasNode(kSource));
    EXPECT_EQ(OutputType(kOp), "int");
}

TEST_F(OperatorTypesTest, ALoopOfOperatorsSettles) {
    const core::NodeId kFirst = CreateOperator("+");
    const core::NodeId kSecond = CreateOperator("+");
    MustLink(kFirst, kSecond, 0);
    MustLink(kSecond, kFirst, 0);
    MustLink(Create(kLiteral, "float"), kFirst, 1);
    EXPECT_EQ(OutputType(kFirst), "float");
    EXPECT_EQ(OutputType(kSecond), "float");
    ExpectConsistent();
}

// ---------------------------------------------------------------------------
// Conflicts further down: refused as a whole

TEST_F(OperatorTypesTest, ALinkThatWouldBreakTheResultIsRefused) {
    const core::NodeId kOp = CreateOperator("+");
    const core::NodeId kInt = Create(kLiteral, "int");
    const core::ConnectionId kKept = MustLink(kInt, kOp, 0);
    const core::ConnectionId kResult =
        MustLink(kOp, Create(kVariable, "int"), 0);

    const auto kOutcome = Link(Create(kLiteral, "float"), kOp, 0);

    EXPECT_FALSE(kOutcome.Succeeded());
    EXPECT_EQ(kOutcome.error_,
              "Connexion refusée. Impossible de passer la sortie « result » de "
              "« Operator » de int à float : elle est reliée à « Variable ». "
              "Supprimez d'abord cette liaison.");
    EXPECT_EQ(kOutcome.blocking_connections_,
              std::vector<core::ConnectionId>{kResult});
    // Nothing changed, the link to replace included.
    EXPECT_TRUE(graph_.GetAllConnections().contains(kKept));
    EXPECT_EQ(graph_.GetAllConnections().size(), 2U);
    EXPECT_EQ(InputType(kOp, 0), "int");
    EXPECT_EQ(OutputType(kOp), "int");
    ExpectConsistent();
}

TEST_F(OperatorTypesTest, ARemovalThatWouldBreakTheResultIsRefused) {
    const core::NodeId kOp = CreateOperator("+");
    const core::NodeId kSource = Create(kLiteral, "float");
    const core::NodeId kTarget = Create(kVariable, "float");
    const core::ConnectionId kLink = MustLink(kSource, kOp, 0);
    const core::ConnectionId kResult = MustLink(kOp, kTarget, 0);

    for (const auto &outcome : {Remove({kLink}), Remove({}, {kSource})}) {
        EXPECT_FALSE(outcome.applied_);
        EXPECT_NE(outcome.error_.find("Suppression refusée."),
                  std::string::npos);
        EXPECT_EQ(outcome.blocking_connections_,
                  std::vector<core::ConnectionId>{kResult});
    }
    EXPECT_EQ(graph_.GetAllConnections().size(), 2U);
    EXPECT_EQ(OutputType(kOp), "float");

    // Only the final state counts: both at once is fine.
    EXPECT_TRUE(Remove({kLink, kResult}).applied_);
    EXPECT_EQ(OutputType(kOp), "int");
}

TEST_F(OperatorTypesTest, AFloatCannotReachAModuloThroughAnotherOperator) {
    const core::NodeId kSum = CreateOperator("+");
    const core::NodeId kModulo = CreateOperator("%");
    MustLink(kSum, kModulo, 0);
    const auto kOutcome = Link(Create(kLiteral, "float"), kSum, 0);
    EXPECT_FALSE(kOutcome.Succeeded());
    EXPECT_EQ(kOutcome.blocking_connections_.size(), 1U);
    EXPECT_EQ(OutputType(kSum), "int");
    ExpectConsistent();
}

// ---------------------------------------------------------------------------
// Property changes

TEST_F(OperatorTypesTest, SwitchingToModuloWithAFloatOperandIsRefused) {
    const core::NodeId kOp = CreateOperator("+");
    const core::ConnectionId kLink =
        MustLink(Create(kLiteral, "float"), kOp, 1);

    const auto kOutcome = Set(kOp, properties::kOperator, "%");
    EXPECT_FALSE(kOutcome.applied_);
    EXPECT_NE(kOutcome.error_.find("modulo"), std::string::npos);
    EXPECT_EQ(kOutcome.blocking_connections_,
              std::vector<core::ConnectionId>{kLink});
    EXPECT_EQ(
        std::any_cast<std::string>(
            graph_.GetNode(kOp)->GetProperty(properties::kOperator)->value_),
        "+");

    ASSERT_TRUE(Remove({kLink}).applied_);
    EXPECT_TRUE(Set(kOp, properties::kOperator, "%").applied_);
}

TEST_F(OperatorTypesTest, ASourceTypeChangeReachesTheOperator) {
    const core::NodeId kOp = CreateOperator("+");
    const core::NodeId kSource = Create(kLiteral, "int");
    MustLink(kSource, kOp, 0);

    ASSERT_TRUE(Set(kSource, properties::kType, "float").applied_);
    EXPECT_EQ(InputType(kOp, 0), "float");
    EXPECT_EQ(OutputType(kOp), "float");
    ExpectConsistent();

    const auto kRefused = Set(kSource, properties::kType, "string");
    EXPECT_FALSE(kRefused.applied_);
    EXPECT_EQ(OutputType(kSource), "float");
    ExpectConsistent();
}

// ---------------------------------------------------------------------------
// Copies

TEST_F(OperatorTypesTest, ACopyWithoutItsInputsGoesBackToTheDefault) {
    const core::NodeId kOp = CreateOperator("+");
    MustLink(Create(kLiteral, "float"), kOp, 0);
    const core::NodeId kCopy = graph_.DuplicateNode(kOp).Id();
    EXPECT_EQ(editor::ui::ResolveCopiedNodes(graph_, nodes_.get(), {kCopy}),
              0U);
    EXPECT_EQ(InputType(kCopy, 0), "int");
    EXPECT_EQ(OutputType(kCopy), "int");
    EXPECT_EQ(OutputType(kOp), "float");
}

TEST_F(OperatorTypesTest, PastedLinksThatNoLongerFitAreDropped) {
    const core::NodeId kSource = Create(kLiteral, "float");
    const core::NodeId kOp = CreateOperator("+");
    const core::NodeId kTarget = Create(kVariable, "float");
    MustLink(kSource, kOp, 0);
    MustLink(kOp, kTarget, 0);

    const auto kPaste = [this](const std::vector<core::NodeId> &originals) {
        std::vector<editor::ui::PlacedNode> placed;
        for (const core::NodeId kId : originals) {
            placed.push_back({.id_ = kId, .title_ = "", .position_ = {0, 0}});
        }
        editor::ui::NodeClipboard clipboard;
        clipboard.Copy(graph_, placed);
        std::vector<core::NodeId> ids;
        for (const auto &node : clipboard.Paste(graph_, {0, 0})) {
            ids.push_back(node.id_);
        }
        return editor::ui::ResolveCopiedNodes(graph_, nodes_.get(), ids);
    };

    EXPECT_EQ(kPaste({kSource, kOp, kTarget}), 0U);
    EXPECT_EQ(graph_.GetAllConnections().size(), 4U);
    // Without the float literal, the copy computes in int.
    EXPECT_EQ(kPaste({kOp, kTarget}), 1U);
    EXPECT_EQ(graph_.GetAllConnections().size(), 4U);
    ExpectConsistent();
}

}  // namespace
