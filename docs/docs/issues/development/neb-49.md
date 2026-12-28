---
id: neb-49
title: "NEB-49: Module default folder"
sidebar_label: "NEB-49: Module default folder"
sidebar_position: 49
---

# Module default folder

## What ?

Add a configuration file for the application's default settings, starting with the folder used to load modules.

## How ?

Read the configuration when the application starts and load modules from the configured folder. Provide default settings when no configuration file exists.

## Warnings

* A missing folder or invalid module should produce a clear message.
* Existing configuration must not be overwritten automatically.

## Acceptance criteria

* A configuration file defines the default module folder.
* Users can change this folder without modifying the code.
* Available modules are loaded from this folder at startup.
* The application can start with default settings when the configuration is missing.
* Invalid configuration values and module loading errors are clearly reported.
* An example configuration and a short explanation are provided.

## Metadata

- **Identifier**: `NEB-49`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: M
- **Assignee**: Nolan (Nolfews)
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 8
- **Labels**: Type > Production
- **Created**: 2026-09-30
- **Completed**: 2026-10-22
- **Updated**: 2026-12-12

## Pull requests

- [🔀 Module default folder and configuration setup](https://github.com/Nebula-EIP/Nebula-App/pull/66)
