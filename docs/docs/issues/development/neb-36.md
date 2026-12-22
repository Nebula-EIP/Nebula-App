---
id: neb-36
title: "NEB-36: Moteur de rendu : Liens entre nodes"
sidebar_label: "NEB-36: Moteur de rendu : Liens entre nodes"
sidebar_position: 36
---

# Moteur de rendu : Liens entre nodes

**What ?**
Afficher les connexions entre ports, et permettre d'en créer et d'en supprimer à la souris.

**How ?**

* Un lien est une courbe de Bézier qui va d'un port de sortie à un port d'entrée.
* On fait un drag depuis un port ; un lien fantôme suit la souris ; si on relâche sur un port compatible, la connexion est créée.
* La validité de la connexion est décidée par le graphe. Le rendu se contente d'afficher le résultat.

**Warnings**

* Les règles de connexion (type, nombre de liens par entrée, cycles) sont à clarifier **avant** de coder, et ne doivent pas être dupliquées dans le rendu.
* Le hit-test sur une courbe est plus coûteux que sur un rectangle.

**Acceptance criteria**

* Les liens existants sont dessinés et suivent les nodes quand on les déplace.
* Création par drag d'une sortie vers une entrée : le lien fantôme est visible pendant le drag, et relâcher dans le vide annule.
* Une connexion invalide est refusée avec un retour visuel (le port passe en rouge).
* On peut sélectionner un lien puis le supprimer avec la touche Suppr.
* Le graphe et l'affichage restent cohérents après chaque création et chaque suppression.

## Metadata

- **Identifier**: `NEB-36`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: M
- **Assignee**: Mathys Fillion
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 4
- **Labels**: Type > Production
- **Created**: 2026-09-23
- **Completed**: 2026-09-28
- **Updated**: 2026-12-12

## Pull requests

- [✨ Implement node connections rendering and drag-and-drop interactions](https://github.com/Nebula-EIP/Nebula-App/pull/53)
