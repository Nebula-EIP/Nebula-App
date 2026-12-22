---
id: neb-34
title: "NEB-34: Lib d'accès aux nodes des modules pour l'affichage"
sidebar_label: "NEB-34: Lib d'accès aux nodes des modules pour l'affichage"
sidebar_position: 34
---

# Lib d'accès aux nodes des modules pour l'affichage

**What ?**
Encapsuler l'accès aux nodes fournis par les modules dans une lib propre. Le rendu doit pouvoir afficher un node sans connaître le ModuleLoader ni les capabilities.

**How ?**

* Créer une façade `NodeCatalog` au-dessus de `ModuleLoader::capabilities<INodeListCapability>()`.
* Elle expose des descripteurs : id, nom, catégorie, ports (nom, type, entrée ou sortie) et `ModuleId` d'origine.
* Les descripteurs contiennent des données copiées (`std::string`), jamais de vues vers la mémoire du module.
* Le catalogue se met à jour à chaque load et unload de module.

**Warnings**

* `registerNode()` renvoie un `const std::string_view *` sans durée de vie documentée : il faut copier la valeur tout de suite et ne jamais garder le pointeur.
* Au unload, tout ce qui pointe dans la lib déchargée devient invalide : il faut purger les entrées du module **avant** de le décharger.
* Ne pas redéclarer `ModuleId`.

**Acceptance criteria**

* L'API est documentée dans le header : lister les nodes, chercher par id, filtrer par module.
* Aucun type du ModuleLoader ni des capabilities n'apparaît dans l'API publique.
* Tests avec les fixtures existantes :
  * après un load, les nodes du module sont présents ;
  * après un unload, ils ont disparu ;
  * un module sans node donne un catalogue vide.
* ASan est clean après un unload.

## Metadata

- **Identifier**: `NEB-34`
- **Status**: Done
- **Priority**: High
- **Estimate**: M
- **Assignee**: Mathys Fillion
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 4
- **Labels**: Type > Production
- **Created**: 2026-09-23
- **Completed**: 2026-09-25
- **Updated**: 2026-12-12

## Pull requests

- [✨ Implement NodeCatalog facade for module nodes](https://github.com/Nebula-EIP/Nebula-App/pull/50)
