---
id: neb-22
title: "NEB-22: 1. Implement the module loader and its tests"
sidebar_label: "NEB-22: 1. Implement the module loader and its tests"
sidebar_position: 22
---

# 1. Implement the module loader and its tests

## What ?

Implement ModuleLoader so the application can load a module from a shared library, access its capabilities, and unload it safely.

This issue can start immediately. Use fake test modules instead of waiting for the C module.

## How ?

* Implement the methods declared in src/new_core/modules/loader.hpp.
* Add shared-library loading for Windows and Linux.
* Find and call the CreateModule factory declared in create_module.hpp.
* Assign a module ID, initialize the module, and check that its types and nodes capabilities are available.
* Store the module instance and its library handle.
* Implement lookup by ID/name and retrieval of loaded modules and capabilities.
* Implement unload, unloadAll, and automatic cleanup when the loader is destroyed.
* Add small shared-library fixtures and register their tests in CMake/CTest.

Fix the shared interface problems needed to compile this implementation: conflicting ModuleId definitions and the invalid ITypeListCapability declaration. Share the corrected interfaces with Nola and Nathan early.

## Warnings

* Keep the loader independent of the C module and the GUI.
* Destroy the module before closing its shared library.
* A failed load must release everything created during the attempt.
* Returned pointers and views must have a documented lifetime.
* Define one clear error-reporting convention and use it consistently.

## Acceptance criteria

- [ ] A valid test module loads on Windows and Linux.
- [ ] The loaded module has a unique, nonzero ID.
- [ ] Lookup by ID/name and capability retrieval work.
- [ ] Missing mandatory capabilities are rejected.
- [ ] Missing optional capabilities are accepted.
- [ ] Tests cover a missing file, invalid library, missing factory, null factory result, and failed initialization.
- [ ] Tests cover duplicate loading, unknown lookups, and unloading by ID/name.
- [ ] unloadAll and loader destruction clean up every loaded module.
- [ ] Cleanup order and recovery after a failed load are tested.
- [ ] Tests run without opening a window.

## Metadata

- **Identifier**: `NEB-22`
- **Status**: Done
- **Priority**: Urgent
- **Estimate**: L
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Milestone**: M0 - Project Setup
- **Cycle**: Cycle 2
- **Created**: 2026-09-11
- **Completed**: 2026-09-14
- **Updated**: 2026-12-12

## Pull requests

- [✨ Implement ModuleLoader and SharedLibrary for dynamic module management](https://github.com/Nebula-EIP/Nebula-App/pull/44)
