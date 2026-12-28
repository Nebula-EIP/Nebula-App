---
id: neb-26
title: "NEB-26: 5. Implement C node rendering and its editor adapter"
sidebar_label: "NEB-26: 5. Implement C node rendering and its editor adapter"
sidebar_position: 26
---

# 5. Implement C node rendering and its editor adapter

## What ?

Describe how C nodes should look and make those descriptions visible and editable in the application.

Keep the C-specific descriptions separate from the generic drawing code.

## How ?

* Reuse the existing RendererCapability by registering C node providers.
* Put C-specific providers under src/modules/c/renderer/.
* For each node family, return the appropriate ComponentList using Nathan's catalogue and Nola's property schema.
* Add a generic adapter under src/editor/ui/ that draws the component variants used by these providers.
* Keep Raylib calls in the editor adapter.
* Connect widget callbacks to controlled node-property updates through the interface agreed with Mathtys.
* Maintain widget focus/input state per node.
* Add provider tests and interaction tests.

## Warnings

* RendererCapability already exists and is final. Use composition/provider registration.
* Its current implementation returns component descriptions; it does not draw widgets.
* Do not add C-specific node switches to the editor adapter. It should dispatch on generic component variants.
* Do not modify the const PropertyMap directly or capture unsafe references.
* Release callbacks before their module is unloaded.

## Acceptance criteria

- [X] Every C node family has a rendering provider.
- [X] Node titles, pins, and relevant property controls are displayed.
- [X] The editor adapter supports every component variant used by the C providers.
- [X] The C module contains no Raylib calls.
- [X] The editor adapter contains no hardcoded C node/property identifiers.
- [X] Editing a control updates the targeted node and the next frame shows its new value.
- [X] Two node instances keep independent values and focus.
- [X] Disabled/read-only controls and numeric bounds are respected.
- [X] Missing or incorrectly typed properties are handled explicitly.
- [X] Unsupported nodes/components have an explicit fallback.
- [X] Deleting a node clears its widget state and makes retained actions harmless.
- [X] Provider and interaction tests pass alongside the existing renderer tests.
- [X] Integration with Mathtys's application confirms visible and editable C nodes.

## Metadata

- **Identifier**: `NEB-26`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: L
- **Assignee**: Nolan (Nolfews)
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Milestone**: M0 - Project Setup
- **Cycle**: Cycle 3
- **Created**: 2026-09-11
- **Completed**: 2026-09-21
- **Updated**: 2026-12-12

## Pull requests

- [🔀 implement c node rendering and its editor adapter](https://github.com/Nebula-EIP/Nebula-App/pull/47)
