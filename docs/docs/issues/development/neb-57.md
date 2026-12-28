---
id: neb-57
title: "NEB-57: Check the graph before generating C++"
sidebar_label: "NEB-57: Check the graph before generating C++"
sidebar_position: 57
---

# Check the graph before generating C++

## What ?

Check whether the graph can be converted into C++ and explain what users need to fix.

## How ?

Adapt the existing graph checks to the current node system. Run them before export or compilation and highlight the affected nodes.

## Warnings

* A graph may be incomplete while the user is editing it.
* Valid loop nodes must not be rejected as invalid circular connections.

## Acceptance criteria

* Missing required connections are detected.
* Incompatible values and unsupported nodes are reported.
* Invalid circular dependencies are detected.
* Error messages explain the problem and identify the affected nodes.
* Users can continue editing an incomplete graph.
* Export and compilation stop when blocking errors remain.
* Valid graphs pass the checks consistently.

## Metadata

- **Identifier**: `NEB-57`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: L
- **Assignee**: Mathys Fillion
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 11
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-11-15
- **Updated**: 2026-12-12

## Pull requests

- [✨ Validate graph and highlight errors before C++ code generation](https://github.com/Nebula-EIP/Nebula-App/pull/72)
