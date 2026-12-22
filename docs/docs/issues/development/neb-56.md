---
id: neb-56
title: "NEB-56: Save and reopen a project"
sidebar_label: "NEB-56: Save and reopen a project"
sidebar_position: 56
---

# Save and reopen a project

## What ?

Allow users to save their graph and reopen it later without losing their work.

## How ?

Adapt the existing .nebula save format to the current graph and add New, Open, Save, and Save As actions.

Connect these actions to the shortcut system where appropriate.

## Warnings

* Saving a project must preserve its editable nodes and layout.
* Older project files may need conversion or a clear compatibility message.

## Acceptance criteria

* Users can create, save, and reopen a .nebula project.
* Node settings, connections, and canvas positions are preserved.
* Save As allows users to choose another filename or location.
* Missing modules and invalid files produce understandable messages.
* A failed save does not damage the previous file.
* Users are warned before closing or replacing a project with unsaved changes.

## Metadata

- **Identifier**: `NEB-56`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: L
- **Assignee**: nathan.bezard
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 11
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-11-13
- **Updated**: 2026-12-12

## Pull requests

- [✨ Added save and open of nebula files](https://github.com/Nebula-EIP/Nebula-App/pull/68)
