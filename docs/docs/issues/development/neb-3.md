---
id: neb-3
title: "NEB-3: Document the module lib (ModuleLoader) on the wiki"
sidebar_label: "NEB-3: Document the module lib (ModuleLoader) on the wiki"
sidebar_position: 3
---

# Document the module lib (ModuleLoader) on the wiki

**What ?**
Une page wiki qui explique la lib `src/new_core/modules/` : à quoi elle sert, comment écrire un module et comment le charger.

**How ?**

* Partir de `src/new_core/modules/loader.md` et du handoff, et en faire un guide pratique.
* Ajouter un exemple de module minimal, compilé et testé.
* Mettre un lien vers `loader.md` pour le détail plutôt que tout recopier.

**Warnings**

* `loader.md` fait foi : le wiki ne doit pas le contredire.
* Mettre en avant les pièges :
  * `NEBULA_MODULE_EXPORT` est obligatoire, sinon rien n'est exporté sous Windows.
  * `ModuleId` est défini uniquement dans `graph/datatypes.hpp`.
  * La durée de vie des pointeurs renvoyés par `registerType()` / `registerNode()` n'est pas garantie.

**Acceptance criteria**

* La page contient les sections : Présentation, Créer un module, Charger/décharger, Erreurs, Cycle de vie, Limitations connues, Tests.
* L'exemple de module minimal se copie-colle tel quel et compile sous Linux et Windows.
* Un tableau liste les 6 exceptions de `load()`, avec pour chacune la cause et quoi faire.
* L'ordre de cleanup est expliqué : `shutdown()`, puis le destructeur, puis la fermeture de la lib.
* La commande pour lancer les tests est indiquée.
* Un dev qui n'a pas travaillé sur le loader arrive à écrire un module avec la page seule.

## Metadata

- **Identifier**: `NEB-3`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: M
- **Assignee**: Jean Bizeul
- **Project**: Nebula - Application
- **Milestone**: M0 - Project Setup
- **Cycle**: Cycle 4
- **Labels**: Type > Documentation
- **Created**: 2026-09-01
- **Completed**: 2026-09-27
- **Updated**: 2026-09-27
