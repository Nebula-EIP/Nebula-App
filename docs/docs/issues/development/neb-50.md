---
id: neb-50
title: "NEB-50: Add a modular shortcut and contextual menu system"
sidebar_label: "NEB-50: Add a modular shortcut and contextual menu system"
sidebar_position: 50
---

# Add a modular shortcut and contextual menu system

## What ?

Add a modular shortcut system that can open menus at the mouse position, similar to Blender.

The system should make adding new shortcuts and menus as simple as possible.

## How ?

Provide a shared way to register an action, assign its shortcut, and optionally display it in a menu.

Use node creation as the first example: a shortcut such as Shift+A opens the available nodes menu under the cursor.

Allow future features to reuse this system without rewriting shortcut handling.

## Warnings

* Shortcuts must not trigger unrelated actions while the user is typing in a text field.
* Menus must remain visible near the edges of the window.
* The system must remain reusable for actions other than node creation.

## Acceptance criteria

* A documented shortcut opens a menu at the mouse position.
* Users can select an action from the menu.
* Escape or clicking outside closes the menu.
* New shortcuts can be added without modifying the shared shortcut-handling logic.
* An action can be reused in the toolbar, a contextual menu, and a keyboard shortcut.
* Keyboard bindings can be changed through configuration.
* The same action behaves identically regardless of how it is triggered.
* A short example explains how to add a new action, shortcut, and menu entry.

## Metadata

- **Identifier**: `NEB-50`
- **Status**: Done
- **Priority**: High
- **Estimate**: M
- **Assignee**: Mathys Fillion
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 5
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-10-03
- **Updated**: 2026-12-12

## Pull requests

- [✨ Add modular shortcut and contextual menu system](https://github.com/Nebula-EIP/Nebula-App/pull/56)
