---
id: neb-24
title: "NEB-24: 3. Implement the C node capability by porting the existing nodes"
sidebar_label: "NEB-24: 3. Implement the C node capability by porting the existing nodes"
sidebar_position: 24
---

# 3. Implement the C node capability by porting the existing nodes

## What ?

Implement INodeListCapability so the C module provides the node catalogue, pins, and default properties currently defined in the legacy core.

## How ?

* Read the existing implementations in src/core/nodes/.
* Create the C node capability under src/modules/c/nodes/.
* Implement GetAvailableNodes, InitializePropertyTypes, and GetNodeConfiguration.
* Port these ten node families:

  Literal, Variable, Function, FunctionInput, FunctionOutput,

  Operator, Print, Condition, Loop, and For.
* For each family, define its name, description, input/output pins, and default properties.
* Use the types and property schema provided by Nolan.
* Handle configurations that vary with operator kind or function signature.
* Add parameterized tests for the catalogue and configurations.

## Warnings

* Port node data and configuration here. Rendering belongs to Arthuryan's issue.
* Do not copy dependencies on NodeBase, Raylib, or the legacy code generator.
* Unary/binary operators and function parameters require different pin layouts.
* If the current interface cannot express a required configuration, agree on the smallest change with Jean.
* Function bodies must not embed the legacy core::Graph in the new model.

## Acceptance criteria

- [ ] All ten node families appear exactly once in the catalogue.
- [ ] Every family returns the expected pins and default properties.
- [ ] A short mapping table records the old node and its new configuration.
- [ ] Tests cover each family and the unary/binary operator variants.
- [ ] Function configurations preserve parameter and return-type information.
- [ ] Pin types use IDs resolved by the C type capability.
- [ ] Unknown node types and missing required type mappings are handled explicitly.
- [ ] Separate configurations do not share mutable properties.
- [ ] The capability can be tested without a window.
- [ ] Nolan can integrate the capability into the C module.

## Metadata

- **Identifier**: `NEB-24`
- **Status**: Done
- **Priority**: High
- **Estimate**: L
- **Assignee**: Mathys Fillion
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Milestone**: M0 - Project Setup
- **Cycle**: Cycle 3
- **Created**: 2026-09-11
- **Completed**: 2026-09-21
- **Updated**: 2026-12-12

## Pull requests

- [✨ Implement C node capability and port legacy nodes](https://github.com/Nebula-EIP/Nebula-App/pull/48)
