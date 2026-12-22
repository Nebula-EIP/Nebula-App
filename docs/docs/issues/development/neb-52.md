---
id: neb-52
title: "NEB-52: Edit node values and settings"
sidebar_label: "NEB-52: Edit node values and settings"
sidebar_position: 52
---

# Edit node values and settings

## What ?

Allow users to change a node's values and settings directly in the editor.

## How ?

Connect the existing editing controls to the selected node. Display the fields relevant to that node, such as its value, variable name, or operator.

## Warnings

* Changes must update the actual graph, not only what is displayed.
* Changing a node's type may make some existing connections invalid.

## Acceptance criteria

* Selecting a node displays its editable settings.
* Users can change literal values, variable names, and supported operators.
* Current values are displayed correctly.
* Invalid values show a clear explanation.
* Changes are reflected in the generated C++.
* Connections affected by a type change are handled explicitly.

## Metadata

- **Identifier**: `NEB-52`
- **Status**: Done
- **Priority**: High
- **Estimate**: L
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 8
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-10-20
- **Updated**: 2026-12-12

## Pull requests

- [Neb 52 edit node values and settings](https://github.com/Nebula-EIP/Nebula-App/pull/64)
- [✨ Neb 52 edit node values and settings](https://github.com/Nebula-EIP/Nebula-App/pull/65)
