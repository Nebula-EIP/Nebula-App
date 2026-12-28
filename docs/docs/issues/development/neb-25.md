---
id: neb-25
title: "NEB-25: 4. Start the GUI, load a module, and connect it to the editor"
sidebar_label: "NEB-25: 4. Start the GUI, load a module, and connect it to the editor"
sidebar_position: 25
---

# 4. Start the GUI, load a module, and connect it to the editor

## What ?

Update the existing application entry point so it opens the GUI first, then loads a module and makes its nodes available in the editor.

## How ?

* Update src/editor/main.cpp and keep startup logic in a small application class.
* Open the Raylib window and check that initialization succeeded.
* Display an initial frame, then load the module path supplied as a command-line argument.
* Use ModuleLoader.
* Build the node creation menu from the module's node capability.
* Add the minimal new-core creation path that converts NodeConfiguration into a node with an owning module, pins, and properties.
* Connect the created nodes to graphical adapter.
* Handle startup errors and application shutdown.

Coordinate the adapter interface with Arthuryan early: this issue owns startup and node creation; his issue owns drawing widgets and handling their interactions.

## Warnings

* A graphical main already exists. Replace its hardcoded legacy node setup instead of adding another entry point.
* The new Node/Graph headers currently lack the implementation needed to instantiate nodes. Include the minimal required implementation in this issue.
* The old and new graph classes are both named core::Graph. Keep their implementations in separate targets.
* Full graph migration, Save/Load, code generation, and advanced graph interactions are outside this issue.

## Acceptance criteria

- [ ] A documented command starts the application with a module path.
- [ ] The window is initialized and an initial frame is shown before module loading.
- [ ] A failed window initialization prevents module loading.
- [ ] A failed module load displays an understandable error and leaves the application closable.
- [ ] The node creation menu comes from the loaded module.
- [ ] A Literal and a Variable can be created from their module configurations.
- [ ] Created nodes retain their owning module and independent properties.
- [ ] Created nodes are displayed through Arthuryan's adapter.
- [ ] Missing optional rendering support uses a generic fallback.
- [ ] Startup order and basic node creation are covered by automated tests.
- [ ] Shutdown releases UI callbacks and nodes before unloading modules, then closes the window.
- [ ] A manual smoke test confirms loading, node creation, editing, and clean shutdown.

## Metadata

- **Identifier**: `NEB-25`
- **Status**: Done
- **Priority**: High
- **Estimate**: L
- **Assignee**: nathan.bezard
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Milestone**: M0 - Project Setup
- **Cycle**: Cycle 4
- **Created**: 2026-09-11
- **Completed**: 2026-09-23
- **Updated**: 2026-12-12

## Pull requests

- [✨ Add new main and app structure](https://github.com/Nebula-EIP/Nebula-App/pull/49)
