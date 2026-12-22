---
id: neb-78
title: "NEB-78: Start the application maximized on the current screen"
sidebar_label: "NEB-78: Start the application maximized on the current screen"
sidebar_position: 78
---

# Start the application maximized on the current screen

## What ?

Make the application open at the available screen size instead of using a small fixed window.

## How ?

Start the window maximized on the screen where it opens, while keeping normal window controls available.

Make the canvas and interface adapt to the resulting window size.

## Warnings

* Respect the available screen area, including the taskbar and system panels.
* Different monitor sizes and display scaling settings must be handled correctly.

## Acceptance criteria

* The application starts maximized on the appropriate screen.
* The window remains within that screen's available area.
* Users can restore, resize, minimize, and close it normally.
* The canvas and toolbar adapt correctly when the window size changes.
* The behavior works with multiple monitors and different display scales.
* Startup and resizing are checked on Windows and Linux.

## Metadata

- **Identifier**: `NEB-78`
- **Status**: Done
- **Priority**: High
- **Estimate**: XS
- **Assignee**: nathan.bezard
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 7
- **Labels**: Type > Production
- **Created**: 2026-10-01
- **Completed**: 2026-10-13
- **Updated**: 2026-12-12

## Pull requests

- [✨ Start the application at fullsize](https://github.com/Nebula-EIP/Nebula-App/pull/62)
