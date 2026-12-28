---
id: neb-37
title: "NEB-37: Moteur de rendu : Upper bar"
sidebar_label: "NEB-37: Moteur de rendu : Upper bar"
sidebar_position: 37
---

# Moteur de rendu : Upper bar

**What ?**
Une barre en haut de l'application qui donne accès aux actions principales.

**How ?**

* Elle est dessinée au-dessus du canvas, avec une hauteur fixe, et n'est pas affectée par le pan ou le zoom.
* Menus proposés :
  * **Fichier** : Nouveau, Ouvrir, Enregistrer, Quitter.
  * **Modules** : Charger, liste des modules chargés, Décharger.
  * **Affichage** : Recentrer, Zoom 100 %.
* Chaque action passe par une commande (callback), pas par un appel direct au core.

**Warnings**

* Le contenu exact des menus est à valider avec l'équipe avant de coder.
* Un clic sur la barre ne doit pas être transmis au canvas.
* `load()` lève une exception spécifique à chaque type d'erreur : il faut l'attraper et afficher un message, pas crasher.
* Le comportement quand on décharge un module dont des nodes sont dans le graphe est à définir : refuser, ou supprimer ces nodes.

**Acceptance criteria**

* La barre fait toute la largeur de la fenêtre et reste fixe pendant le pan, le zoom et le redimensionnement.
* Les menus s'ouvrent au clic et se ferment au clic extérieur ou avec Échap.
* « Charger un module » ouvre un sélecteur de fichier, et le module apparaît ensuite dans la liste.
* En cas d'erreur de chargement, un message indique la cause et l'application reste utilisable.
* « Recentrer » et « Zoom 100 % » fonctionnent.
* Les actions pas encore implémentées sont grisées.

## Metadata

- **Identifier**: `NEB-37`
- **Status**: Done
- **Priority**: Medium
- **Estimate**: M
- **Assignee**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 5
- **Labels**: Type > Production
- **Created**: 2026-09-23
- **Completed**: 2026-09-29
- **Updated**: 2026-12-12

## Pull requests

- [✨ Implement TopBar UI component with menu functionality](https://github.com/Nebula-EIP/Nebula-App/pull/54)
