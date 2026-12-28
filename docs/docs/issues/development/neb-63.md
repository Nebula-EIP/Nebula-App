---
id: neb-63
title: "NEB-63: Apply the project color palette"
sidebar_label: "NEB-63: Apply the project color palette"
sidebar_position: 63
---

# Apply the project color palette

## What ?

Apply the project's color palette across the editor to create a consistent and readable interface.

## How ?

Use the chosen palette to define colors for the background, nodes, connections, menus, buttons, and interaction states.

Keep these colors in one shared place so future changes are easy to apply.

## Warnings

* The reference palette must be identified before applying the changes.
* Text and connections must remain readable against their backgrounds.
* Selection and errors must remain easy to recognize.

## Acceptance criteria

* The palette is documented with its color values and intended uses.
* The canvas, toolbar, menus, nodes, and connections use the chosen palette.
* Normal, hovered, selected, disabled, and error states have consistent colors.
* Text, icons, and connections remain clearly visible.
* Node and connection colors retain any useful meaning they already convey.
* Shared interface colors can be updated from one place.
* The result is visually checked on a graph containing different node types and states.

## Metadata

- **Identifier**: `NEB-63`
- **Status**: Done
- **Priority**: Low
- **Estimate**: S
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 11
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-11-16
- **Updated**: 2026-12-12

## Pull requests

- [🔀 Neb 63 apply the project color palette](https://github.com/Nebula-EIP/Nebula-App/pull/70)
