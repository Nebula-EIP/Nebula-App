---
id: neb-89
title: "NEB-89: Audit and fix existing C module nodes (missing pins, properties, and inconsistencies)"
sidebar_label: "NEB-89: Audit and fix existing C module nodes (missing pins, properties, and inconsistencies)"
sidebar_position: 89
---

# Audit and fix existing C module nodes (missing pins, properties, and inconsistencies)

## What ?

Perform a complete review of all existing nodes in the C module to identify design flaws, missing pins, or incomplete properties (such as the `For` loop node missing an output pin to retrieve its iterator `i`), document the issues found, and fix them.

## How ?

* Audit every node registered in the C module (`nodes_list.cpp`, `c_node_list_capability.cpp`, and their corresponding renderers/exporters).
* Check inputs, outputs, execution flow pins, data types, and properties for each node (`Variable`, `Operator`, `If`, `While`, `For`, `Function`, `FunctionCall`, `FunctionInput`, `FunctionOutput`, `Print`, etc.).
* List all identified defects and missing capabilities.
* Implement the fixes across the node definitions, rendering components, and unit tests.

## Warnings

* Modifying node pin definitions or properties may impact existing unit tests, node rendering (`modules/c/renderer`), and code generation/export logic.
* Ensure pin types (execution flow vs. data pins) remain consistent across all control-flow and data nodes.

## Acceptance criteria

* Every existing C node has been audited and all defects/missing pins are listed.
* Loop nodes (such as `For`) expose the necessary pins/values (e.g., an output pin for the loop iterator `i`).
* All other identified node issues (missing input/output pins, wrong types, or missing properties) are fixed.
* Node rendering and unit tests are updated and passing.

## Metadata

- **Identifier**: `NEB-89`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: S
- **Assignee**: Mathys Fillion
- **Project**: Nebula - Application
- **Milestone**: M1 - First Version / Prototype
- **Cycle**: Cycle 9
- **Labels**: Type > Bug
- **Created**: 2026-10-29
- **Completed**: 2026-10-29
- **Updated**: 2026-12-12

## Pull requests

- [🐛 Fix missing pins, operators, and dynamic pin types on C module nodes](https://github.com/Nebula-EIP/Nebula-App/pull/69)
