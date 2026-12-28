---
id: neb-54
title: "NEB-54: Complete node and connection editing"
sidebar_label: "NEB-54: Complete node and connection editing"
sidebar_position: 54
---

# Complete node and connection editing

## What ?

Complete the existing canvas interactions so users can easily connect, disconnect, duplicate, and delete nodes.

## How ?

Reuse the current selection, movement, and connection features. Add the missing actions through menus and shortcuts, and fix incorrect connection display.

## Warnings

* Deleting a node must also remove its connections.
* A displayed connection must attach to the exact input and output selected by the user.

## Acceptance criteria

* Users can connect compatible node inputs and outputs.
* Invalid connections display an understandable message.
* Connections are drawn between the correct points.
* Users can select and delete a connection.
* Users can delete one or several selected nodes.
* Users can duplicate a node while preserving its settings.
* A duplicated node starts without connections to other nodes.
* Existing selection, movement, and zoom interactions continue to work.

## Metadata

- **Identifier**: `NEB-54`
- **Status**: Done
- **Priority**: High
- **Estimate**: M
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 6
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-10-09
- **Updated**: 2026-12-12

## Pull requests

- [🔀 Neb 54 complete node and connection editing](https://github.com/Nebula-EIP/Nebula-App/pull/60)
