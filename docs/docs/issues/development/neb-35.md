---
id: neb-35
title: "NEB-35: Moteur de rendu : Nodes"
sidebar_label: "NEB-35: Moteur de rendu : Nodes"
sidebar_position: 35
---

# Moteur de rendu : Nodes

**What ?**
Afficher les nodes du graphe sur le canvas, et permettre de les sélectionner et de les déplacer.

**How ?**

* Chaque node du graphe a un `NodeView` avec sa position, sa taille calculée à partir du titre et des ports, et son état de sélection.
* Dessin : une boîte avec le titre, les ports d'entrée à gauche, les ports de sortie à droite, et une couleur par type.
* Le hit-test sur les nodes et les ports se fait en coordonnées monde, via la `Camera`.
* Les données du node viennent uniquement de &lt;issue id="8a44f437-efd9-4e7e-b91f-ce9a38156dbe" label="NEB-29" href="https://linear.app/nebula-app-eip/issue/NEB-29/draft-convertir-en-une-belle-lib-le-call-du-module-de-node-pour-faire" /&gt;.

**Warnings**

* Garder l'état visuel (position, sélection) séparé du modèle du graphe.
* Ne pas recalculer la mise en page de chaque node à chaque frame.
* Prévoir les cas limites : noms longs, beaucoup de ports.

**Acceptance criteria**

* Un node s'affiche avec son titre, ses ports d'entrée et de sortie, et une couleur par type.
* Sélection :
  * un clic sélectionne le node ;
  * Ctrl+clic ajoute un node à la sélection ;
  * un clic dans le vide désélectionne ;
  * on peut sélectionner plusieurs nodes avec un rectangle.
* Un drag déplace les nodes sélectionnés et reste correct à tous les niveaux de zoom.
* Le node sélectionné passe au premier plan.
* 200 nodes s'affichent à au moins 60 FPS.
* Le hit-test a des tests unitaires.

## Metadata

- **Identifier**: `NEB-35`
- **Status**: Done
- **Priority**: High
- **Estimate**: L
- **Assignee**: Nolan (Nolfews)
- **Creator**: Arthuryan
- **Project**: Nebula - Application
- **Cycle**: Cycle 4
- **Labels**: Type > Production
- **Created**: 2026-09-23
- **Completed**: 2026-09-27
- **Updated**: 2026-12-12

## Pull requests

- [🔀 Render Node in app for create graph](https://github.com/Nebula-EIP/Nebula-App/pull/51)
