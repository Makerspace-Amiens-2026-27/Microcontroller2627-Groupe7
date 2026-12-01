---
layout: home
nav_order: 1
title: Accueil
permalink: /
---

# WormBoy *(nom provisoire)*

**WormBoy** est une mini-console portable façon *Game Boy* conçue dans le cadre de l'atelier Microcontrôleurs en 2e année pré-ingénieur à UniLaSalle Amiens par Nathan BARONICK, Pio AWAIDA et Timothé LEJOSNE.

**L'objectif :** moderniser le jeu rétro sur console de poche en proposant un duel compétitif rapide, pensé pour une pause d'une dizaine de minutes, sans câble, sans connexion Internet et sans application à installer.

*   **Joueur 1 (console) :** pilote le serpent sur la console portable (carte XIAO ESP32-S3, écran TFT, joystick et boutons) pour manger la nourriture, faire grimper son score et survivre.
*   **Joueur 2 (smartphone) :** rejoint la partie directement depuis son navigateur sur le réseau Wi-Fi local créé par la console, et place des obstacles sur la grille pour construire un parcours et piéger le serpent.

[Notre repo GitHub]({{ site.gh_edit_repository }}){: .btn .btn-primary .fs-5 .mb-4 .mb-md-0 .mr-2 }
[Notre projet sur Onshape](https://cad.onshape.com/){: .btn .fs-5 .mb-4 .mb-md-0 }

{: .a_modifier }
> Remplacez le lien du bouton « Onshape » par le lien de partage de votre document.
> Le bouton « repo GitHub » utilise l'adresse renseignée dans `docs/_config.yml`.

## Le projet en 3D

{% include model3d.html src="assets/models/Otto.glb" alt="Modèle 3D du robot Otto" %}

{: .a_modifier }
> Exportez votre assemblage au format **GLB** (glTF binaire) depuis Onshape
> (clic droit sur l'onglet de l'assemblage > Exporter), placez-le dans `docs/assets/models/`,
> remplacez `Otto.glb` ci-dessus par le nom de votre fichier, puis supprimez `Otto.glb`.
> Gardez le fichier sous **25 Mo**.

## Poster

![Poster du projet](assets/images/poster.jpg)

{: .a_modifier }
> Remplacez `docs/assets/images/poster.jpg` par votre poster (image de moins de **2 Mo**).

## Vidéo

<video src="assets/images/intro_amiens.mp4" controls title="Présentation du projet" style="width: 100%;"></video>

{: .a_modifier }
> Remplacez `docs/assets/images/intro_amiens.mp4` par votre vidéo :
> - 1 min 30 au format vertical ;
> - présentation du projet, fonctionnement, vues du prototype, conclusion ;
> - moins de **25 Mo** (exportez en 720p, par exemple avec HandBrake).
>
> Voir [Créer le poster et la vidéo de présentation](https://doc.makerspace-amiens.fr/workshops/methodologie-de-projet/tutorials/poster-video-presentation/).