---
id: neb-81
title: "NEB-81: Create a node from a link dropped on empty canvas"
sidebar_label: "NEB-81: Create a node from a link dropped on empty canvas"
sidebar_position: 81
---

# Create a node from a link dropped on empty canvas

## What ?

When the user drags a link from a pin and releases it on empty canvas, open the node picker at the drop position. The picker lists only the nodes that have a pin compatible with the dragged one, one entry per compatible pin. Picking an entry creates the node there and connects it to the dragged pin automatically, like Unity Shader Graph.

## How ?

* `NodeCanvas`: when a connection drag ends on nothing (no pin, no node), record a "free drop" with the start pin and the world position. Expose it like `PopPendingConnectionRequest()`, for example `PopPendingLinkDrop()`.
* `Application`: when a free drop is popped, build the candidate list from the `NodeCatalog`:
  * every node with at least one pin in the opposite direction (output dragged → node inputs, input dragged → node outputs) and the same data type;
  * one entry per compatible pin, labelled `Node › pin (type)`, for example `Operator › left (int)`.
* `NodePicker`: add a "connection mode" that takes this filtered list and keeps the same tree and search behaviour. The search should match both node names and pin names. The normal Shift+A and toolbar list must stay unchanged.
* On pick: create the node with `CreateNode()` at the drop position, then connect the dragged pin to the chosen pin through `ui::RequestConnection`, so the usual validation and error messages apply. Place the new node so that the connected pin sits next to the drop point.
* While the picker is open, keep drawing the ghost link from the start pin to the drop position. Escape or a click outside cancels everything.

## Warnings

* **Pin ids**: `NodePinDescriptor` (catalog) has no pin id. The nodes created in the graph get their pin ids from `Graph::AddInputPin`/`AddOutputPin`, in the order of the module configuration. Map the chosen pin by direction and index, or add the id to the descriptor, and check that this matches the created node's real pin id.
* **Compatibility rules**: they must match `RequestConnection`: opposite direction, same type, no link from a node to itself. Extract a shared check instead of writing a second set of rules, otherwise the picker will suggest connections that then fail.
* **Type ids are per module**: they are registered starting at 1 for each module. With several modules loaded, the same id may not be the same type. Compare types within the same module only, or wait for global type ids.
* **Where the drop happens**: dropping on a node body (not on a pin), on the top bar, or outside the window must not open the picker.
* **Input capture**: `NodeCanvas::ProcessInput` is skipped while the pointer is captured, and the picker owns mouse and keyboard while it is open. Make sure the release that opens the picker is not also handled as a canvas click (deselection).
* **Ghost link while dragging**: `GetConnectionDragLine()` currently stops drawing when the mouse button is released. The ghost link needs its own state while the picker is open.

## Acceptance criteria

* Releasing a link drag on empty canvas opens the node picker at the cursor, with the ghost link still drawn from the dragged pin to the drop point.
* Releasing on a pin still creates the link directly, with no picker. Releasing on a node body, the top bar, or outside the canvas does nothing.
* Dragged from an **output**: the picker lists only nodes with at least one **input** of the same type. Dragged from an **input**: only nodes with at least one **output** of the same type.
* A node with several compatible pins appears once per pin, with the pin name and type visible (e.g. `Operator › left (int)` and `Operator › right (int)`).
* No search: same tree as the normal picker (module &gt; categories), with empty folders hidden. With a search: flat list, matching node names and pin names, case-insensitive.
* When no node is compatible, the picker shows "Aucun node" and creates nothing.
* Picking an entry creates exactly one node, with the module's default values, at the drop position, linked to the dragged pin through the chosen pin. The new node becomes the selection.
* The created link follows the same rules as a manual link: if the connection is refused, the node is not created (or is removed) and the usual error notification is shown.
* Escape or a click outside the picker cancels: no node and no link are created, and the ghost link disappears.
* Shift+A and Node &gt; Add Node still list every node, unfiltered.
* Unit tests cover:
  * the filtering (direction, type, several pins of the same node);
  * the free-drop detection in `NodeCanvas` (empty canvas vs pin vs node body);
  * the link created after a pick.

## Setup issue

* **Team**: Nebula team
* **Priority**: Medium
* **Project**: Nebula / POC-App
* **Size**: L
* **Label(s)**: editor, nodes, ui, connections

## Metadata

- **Identifier**: `NEB-81`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: L
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 8
- **Created**: 2026-10-11
- **Completed**: 2026-10-24
- **Updated**: 2026-12-12

## Pull requests

- [✨ Implement link drop functionality for node connections](https://github.com/Nebula-EIP/Nebula-App/pull/67)
