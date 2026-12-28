---
id: neb-23
title: "NEB-23: 2. Implement the C type capability and module structure"
sidebar_label: "NEB-23: 2. Implement the C type capability and module structure"
sidebar_position: 23
---

# 2. Implement the C type capability and module structure

## What ?

Port the existing data types into ITypeListCapability and create the shared-library structure of the C module.

## How ?

* Create a dedicated directory for the C module, such as src/modules/c/.
* Implement ITypeListCapability using the types currently defined by NodeBase::PinDataType.
* Support int, float, bool, string, and void.
* Store the IDs assigned during registration and implement lookup by name and ID.
* Define the shared property schema used by the C nodes: property identifiers, value types, and defaults.
* Implement the module metadata, initialize/shutdown methods, and CreateModule factory.
* Add a CMake shared-library target.
* Integrate Nathan's node capability when it is ready. Integrate Arthuryan's renderer as an optional capability afterward.

## Warnings

* Put C-specific implementations in the C module, not in new_core/modules/capabilities.
* Use the IDs assigned by the core instead of legacy enum values.
* Document that void is also used for execution-flow pins.
* Agree on the property schema with Nathan and Arthuryan before implementing separate copies.
* This issue does not include C code generation.

## Acceptance criteria

- [ ] The five existing types are registered.
- [ ] Invalid or unknown types follow the shared error convention.
- [ ] Name-to-ID and ID-to-name lookups are tested.
- [ ] Registration completion and repeated lookups are tested.
- [ ] Separate module instances do not share mutable registration state.
- [ ] The property schema is documented and shared with the node and rendering implementations.
- [ ] The C module builds as a shared library and exports CreateModule.
- [ ] The final module exposes the real types and nodes capabilities.
- [ ] Jean's loader can load and unload the module.
- [ ] The module does not depend on Raylib or the legacy core.

## Metadata

- **Identifier**: `NEB-23`
- **Status**: Done
- **Priority**: High
- **Estimate**: M
- **Assignee**: Jean Bizeul
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Milestone**: M0 - Project Setup
- **Cycle**: Cycle 3
- **Created**: 2026-09-11
- **Completed**: 2026-09-17
- **Updated**: 2026-12-12

## Pull requests

- [Neb 23 2 implement the c type capability and module structure](https://github.com/Nebula-EIP/Nebula-App/pull/45)
- [✨♻️ Neb 23 2 implement the c type capability](https://github.com/Nebula-EIP/Nebula-App/pull/46)
