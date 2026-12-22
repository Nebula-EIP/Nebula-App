---
id: neb-62
title: "NEB-62: Make the canvas background follow Camera"
sidebar_label: "NEB-62: Make the canvas background follow Camera"
sidebar_position: 62
---

# Make the canvas background follow Camera

## What ?

Make the canvas background move and zoom together with the nodes instead of remaining static on the screen.

## How ?

Make the background follow the same canvas navigation as the nodes, so the grid or pattern stays aligned with the workspace when users move around.

## Warnings

* Moving an individual node must not move the background.
* The toolbar and other interface elements must remain fixed.
* The background should remain readable at different zoom levels.

## Acceptance criteria

* Panning the canvas moves the background and nodes together.
* Zooming keeps the background aligned with the nodes.
* The background does not jump or reset when navigation starts or stops.
* No empty borders appear when moving around the canvas.
* Moving an individual node leaves the background unchanged.
* Menus, toolbars, and other fixed interface elements remain in place.

## Metadata

- **Identifier**: `NEB-62`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: M
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 6
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-10-09
- **Updated**: 2026-12-12

## Pull requests

- [Neb 62 make the canvas background follow camera](https://github.com/Nebula-EIP/Nebula-App/pull/58)
- [✨ Implement adaptive grid system with grid level computation and rend…](https://github.com/Nebula-EIP/Nebula-App/pull/59)
