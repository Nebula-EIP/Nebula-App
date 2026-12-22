---
id: neb-51
title: "NEB-51: Create individual nodes from the toolbar or a shortcut"
sidebar_label: "NEB-51: Create individual nodes from the toolbar or a shortcut"
sidebar_position: 51
---

# Create individual nodes from the toolbar or a shortcut

## What ?

Allow users to add individual nodes provided by loaded modules, using the toolbar or the node creation shortcut.

## How ?

Add an “Add Node” menu to the toolbar and connect it to the menu opened at the mouse position.

Use the existing node catalog to display available nodes.

## Warnings

* The application currently creates one of every available node at startup.
* New nodes must receive the correct default values from their module.

## Acceptance criteria

* A new project starts with an empty canvas.
* Users can browse available nodes from the toolbar.
* The same list is accessible through the node creation shortcut.
* Nodes are grouped by module and can be searched by name.
* Selecting an entry creates one node.
* Users can create multiple instances of the same node.
* Nodes created through the mouse menu appear at the selected canvas position.

## Setup issue

- [ ] Team: Nebula team
- [ ] Priority: High
- [ ] Project: Nebula / POC-App
- [ ] Size: M
- [ ] Label(s): editor, nodes, ui

## Metadata

- **Identifier**: `NEB-51`
- **Status**: Done
- **Priority**: High
- **Estimate**: M
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 6
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-10-11
- **Updated**: 2026-12-12

## Pull requests

- [✨ Add NodePicker class and corresponding unit tests](https://github.com/Nebula-EIP/Nebula-App/pull/61)
