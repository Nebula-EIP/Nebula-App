---
id: neb-93
title: "NEB-93: Convert the configuration system from JSON to YAML"
sidebar_label: "NEB-93: Convert the configuration system from JSON to YAML"
sidebar_position: 93
---

# Convert the configuration system from JSON to YAML

## What ?

Replace `config.json` (read with nlohmann) with `config.yaml` (read with yaml-cpp, already used for `palette.yaml`).

## How ?

* Rewrite `Configuration::Load` in `src/editor/configuration.cpp` with yaml-cpp.
* Change `kDefaultFile` to `config.yaml`, and replace `config.example.json` with `config.example.yaml`.
* Keep the current rules:
  * the file is optional, and the default folder is `modules`;
  * relative paths start from the config file's folder;
  * `--config <path>` still works;
  * the app never writes this file.
* Transition: if `config.yaml` is missing but `config.json` exists, read the JSON and log a deprecation warning. This fallback will be removed later.
* Prepare the structure for upcoming keys, like `language` for i18n.

## Warnings

* Don't touch the `.nebula` format (`nebula_file.cpp` also uses nlohmann): out of scope.
* yaml-cpp throws on invalid YAML or a wrong type. Catch these and convert them into Nebula exceptions with a clear message.
* `config.json` sits at the repo root and points to `build/manual-modules`: check the `.gitignore`.
* Check the `scripts/linux|windows` scripts and the CI in case they use the config file.
* `palette.yaml` stays a separate file: merging the two files is out of scope.

## Acceptance criteria

* `config.yaml` is read at startup and the app behaves exactly as it did with the JSON.
* `config.example.yaml` exists and `config.example.json` is deleted.
* Fallback to `config.json` with a deprecation warning in the logger.
* Invalid YAML gives the same behavior as invalid JSON does today, with a readable message.
* Unit tests for 5 cases: missing file, valid, invalid, relative path, `--config`.
* "Module configuration" section of the README updated.

## Metadata

- **Identifier**: `NEB-93`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: S
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 14
- **Created**: 2026-11-18
- **Completed**: 2026-12-05
- **Updated**: 2026-12-12

## Pull requests

- [♻️ Neb 93 convert the configuration system from json to yaml](https://github.com/Nebula-EIP/Nebula-App/pull/74)
