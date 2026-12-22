---
id: neb-90
title: "NEB-90: Improve text field interactions in nodes"
sidebar_label: "NEB-90: Improve text field interactions in nodes"
sidebar_position: 90
---

# Improve text field interactions in nodes

## What ?

Make node text fields behave like standard text inputs, so values can be edited quickly and precisely.

## How ?

Add a movable caret and a text selection to node fields (text and number), driven by the mouse and the keyboard: click to place the caret, click and drag to select several characters, double-click to select all, arrows / Home / End to move, Shift to extend the selection, Ctrl+A / C / X / V for select all and clipboard. Typing, Backspace and Delete act on the selection when there is one, otherwise around the caret. Keep this logic in the field component (`ui::ComponentAdapter`) and add the missing input wrappers (Delete, Home, End, modifiers, clipboard, double-click).

## Warnings

* Fields currently only append text at the end and Backspace only removes the last character: Enter (commit), Escape (cancel) and live validation must keep working.
* Caret and selection positions must be counted in UTF-8 characters, not bytes.
* While a field is being edited, Ctrl+C / V / A must not trigger node copy/paste or other editor shortcuts.
* Dragging inside a field must not move the node or start a selection on the canvas.
* Everything must work at any camera zoom level.
* Undo inside a field and multi-line input are out of scope.

## Acceptance criteria

* Clicking in a field places the caret at the clicked position.
* Click and drag selects several characters, and the selection is highlighted.
* Double-click selects the whole text, and Ctrl+A does too.
* Arrows, Home and End move the caret, Ctrl+arrows move by word, and Shift extends the selection.
* Typing or pasting replaces the selection.
* Backspace / Delete remove the selection, or the character before / after the caret.
* Ctrl+C / X / V use the system clipboard, and pasted line breaks are removed.
* The caret stays visible: long text scrolls to follow it.
* Node copy/paste and editor shortcuts are not triggered while typing.
* Unit tests cover caret placement, drag selection, double-click, replacement, deletion and clipboard.

## Metadata

- **Identifier**: `NEB-90`
- **Status**: Done
- **Priority**: Low
- **Estimate**: M
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 12
- **Created**: 2026-11-13
- **Completed**: 2026-11-19
- **Updated**: 2026-12-12

## Pull requests

- [✨ enhance ComponentAdapter with caret, selection, and clipboard support](https://github.com/Nebula-EIP/Nebula-App/pull/71)
