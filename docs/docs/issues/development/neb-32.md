---
id: neb-32
title: "NEB-32: Fix : crash aléatoire des tests du ModuleLoader"
sidebar_label: "NEB-32: Fix : crash aléatoire des tests du ModuleLoader"
sidebar_position: 32
---

# Fix : crash aléatoire des tests du ModuleLoader

**What ?**
`tests/new_core/modules/loader_test.cpp` crashe de façon aléatoire. Il faut trouver la cause racine et la corriger.

**How ?**

* Reproduire le crash avec `./loader_test --gtest_repeat=1000 --gtest_shuffle` (noter la seed qui échoue), puis avec `ctest --repeat until-fail:500 -j8`.
* Identifier le ou les tests concernés, et dans quel contexte ça crashe : exécution séquentielle ou parallèle, Linux ou Windows.
* Récupérer une backtrace et relancer sous ASan/TSan.
* Corriger, puis ajouter un test de non-régression si c'est possible.

**Warnings**
Pistes à vérifier :

* **Parallélisme** : `gtest_discover_tests` lance un process par test. Si des tests copient, renomment ou suppriment les mêmes fixtures, ils peuvent entrer en collision.
* **Code appelé après la fermeture de la lib** : un objet statique ou un pointeur de `registerType()` gardé trop longtemps peut provoquer un crash qui n'apparaît qu'avec certains ordres de tests.
* **État partagé entre tests** : loader statique, ids.

À éviter : désactiver le test, ajouter des `sleep` ou des retries. L'estimation XS est probablement sous-estimée si la cause n'est pas évidente.

**Acceptance criteria**

* La cause racine est expliquée en commentaire de l'issue.
* `--gtest_repeat=1000 --gtest_shuffle` passe sans échec.
* `ctest --repeat until-fail:200 -j8` passe sans échec.
* Les tests restent clean sous ASan/UBSan/LSan et passent toujours sous Windows (Wine).
* Les 33 cas sont toujours présents, aucun n'est désactivé.

## Metadata

- **Identifier**: `NEB-32`
- **Status**: Done
- **Priority**: High
- **Estimate**: XS
- **Assignee**: Arthuryan
- **Project**: Nebula - Architecture
- **Cycle**: Cycle 4
- **Labels**: Type > Bug
- **Created**: 2026-09-22
- **Completed**: 2026-09-24
- **Updated**: 2026-12-15
