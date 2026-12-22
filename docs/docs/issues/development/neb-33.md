---
id: neb-33
title: "NEB-33: Moteur de rendu : Socle (fenêtre, boucle, canvas)"
sidebar_label: "NEB-33: Moteur de rendu : Socle (fenêtre, boucle, canvas)"
sidebar_position: 33
---

# Moteur de rendu : Socle (fenêtre, boucle, canvas)

**What ?**
La base du moteur de rendu : une fenêtre, une boucle de rendu et un canvas navigable (pan et zoom). Les nodes, les liens et la barre supérieure se dessineront dessus.

**How ?**

* Créer un module de rendu séparé : le core ne doit pas en dépendre.
* Une classe `Renderer` gère la fenêtre et la boucle (événements, mise à jour, dessin).
* Une classe `Camera` gère la conversion entre coordonnées monde et écran, le pan et le zoom.
* Les couches sont dessinées dans cet ordre : grille, liens, nodes, UI.

**Warnings**

* La conversion monde ↔ écran doit exister à un seul endroit, sinon les clics seront faux dès qu'on zoome.
* La logique de caméra doit être testable sans fenêtre : les tests n'en ouvrent pas.
* Penser au scaling HiDPI sous Windows.

**Acceptance criteria**

* La fenêtre s'ouvre sous Linux et Windows, se redimensionne et se ferme proprement (ASan clean).
* Une grille de fond suit le pan et le zoom.
* Le pan se fait au clic milieu ; le zoom se fait à la molette, centré sur le curseur et borné entre 25 % et 400 %.
* La conversion monde ↔ écran a un test unitaire : un aller-retour redonne le point de départ.
* Le canvas vide tourne à au moins 60 FPS.

## Metadata

- **Identifier**: `NEB-33`
- **Status**: Done
- **Priority**: High
- **Estimate**: M
- **Assignee**: nathan.bezard
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 4
- **Labels**: Type > Production
- **Created**: 2026-09-23
- **Completed**: 2026-09-28
- **Updated**: 2026-12-12

## Pull requests

- [🔀 Camera and render class](https://github.com/Nebula-EIP/Nebula-App/pull/52)
