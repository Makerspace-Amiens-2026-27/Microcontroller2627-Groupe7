---
layout: default
nav_order: 2
title: Objectifs du projet
---

# Objectifs du projet

## Contexte

Ce projet s'inscrit dans le cadre de l'atelier **Microcontrôleurs** de 2e année du cycle pré-ingénieur à **UniLaSalle Amiens**, réalisé en trinôme par Nathan BARONICK, Pio AWAIDA et Timothé LEJOSNE.

L'atelier suit une progression en deux temps qui relie directement les travaux dirigés au projet final :

1. **Construction de la console et jalon Pong (TD) :** prise en main individuelle des modules matériels sur breadboard (boutons, joystick, buzzer, écran), conception et soudure d'une carte électronique dédiée sous KiCad, puis développement d'un premier jeu *Pong*. Ce premier jalon pose les bases techniques indispensables : boucle de jeu non bloquante (*game loop*), gestion des collisions, affichage sans scintillement et structuration par machine à états finis (FSM).
2. **Projet final — Snake multijoueur asymétrique :** réutilisation de la console soudée et de cette architecture logicielle pour concevoir en autonomie un nouveau jeu (*Snake*, nom définitif à définir) enrichi d'un mode multijoueur asymétrique en Wi-Fi avec un second joueur sur navigateur.

## Problème et public cible

**Le constat :** Les mini-consoles rétro portables offrent une prise en main immédiate, mais l'expérience reste généralement solitaire — ou impose un câble de liaison, une seconde console ou l'installation d'une application dédiée pour jouer à deux.

**Le public et l'usage :** Notre console s'adresse à des étudiants, des amis ou des visiteurs (par exemple lors de présentations) souhaitant faire une partie compétitive rapide sur une **pause d'environ 10 minutes**. L'objectif est de proposer un duel accessible, immédiatement compréhensible et totalement autonome : aucun accès à Internet ni installation préalable n'est requis, le second joueur utilisant simplement le navigateur de son smartphone.

**Le principe de jeu :** Les deux joueurs s'affrontent dans un jeu asymétrique :
- Le **Joueur 1** pilote le serpent sur la console portable pour manger la nourriture, augmenter son score et survivre au parcours.
- Le **Joueur 2** intervient depuis son smartphone en plaçant des obstacles sur la grille pour construire un parcours et compliquer la progression du serpent.

Une fois le socle de base validé, l'ajout optionnel de **modifieurs** (traversée des murs, pommes mobiles, etc.) permettra de renouveler les manches sans alourdir les règles initiales.

## Cahier des charges

Les fonctions principales (**FP**) expriment le service rendu aux joueurs ; les fonctions contraintes (**FC**) traduisent les exigences imposées par l'atelier (`C1` à `C8` et `N1` à `N7`) et par notre matériel. La flexibilité va de **F0** (impératif) à **F3** (optionnel / évolutif).

| Fonction | Critère | Niveau attendu | Flexibilité |
|---|---|---|---|
| **FP1 : Permettre au Joueur 1 de jouer au Snake sur la console** | Règles de déplacement, croissance, score et fin de partie (`C1`–`C4`) | Déplacement case par case en 4 directions sans demi-tour, apparition de nourriture sur case libre, arrêt sur collision mur/corps | F0 |
| **FP2 : Permettre au Joueur 2 de placer des obstacles en compétition** | Influence réelle des actions sur la partie et retour visuel (`N3`–`N5`) | Interface web affichant phase et score ; obstacles validés par la console (arbitre) et répercutés sur la partie | F0 |
| **FP3 : Enchaîner les phases de jeu proprement** | États de jeu et transitions (`C5`) | Au minimum : attente, partie et écran de fin gérés par machine à états, avec enchaînement de manches sans redémarrer | F0 |
| **FP4 : Offrir une expérience rapide et accessible** | Compréhension des règles et durée d'une session | Prise en main intuitive en moins d'une minute ; plusieurs manches jouables sur une pause de 10 minutes | F1 |
| **FP5 : Varier les parties avec des modifieurs** | Modes de jeu alternatifs (bonus après validation du socle) | 1 à 2 modifieurs fonctionnels (ex. traversée des murs, pommes mobiles) | F3 |
| **FC1 : Fonctionner sur la console finale soudée** | Intégration matérielle (`C8`) | Démonstration complète réalisée sur le PCB conçu sous KiCad et soudé (hors breadboard) | F0 |
| **FC2 : Assurer une communication locale autonome et temps réel** | Architecture réseau et documentation (`N1`, `N2`, `N7`) | Point d'accès Wi-Fi hébergé par la console sans Internet, échanges WebSocket bidirectionnels, protocole documenté avant codage | F0 |
| **FC3 : Garantir un affichage fluide et un programme réactif** | Stabilité visuelle et temps réel (`C6`, `C7`) | Affichage sans scintillement (rafraîchissement partiel uniquement) et aucun `delay()` dans la boucle principale | F0 |
| **FC4 : Gérer la perte de connexion du Joueur 2** | Tolérance aux coupures réseau (`N6`) | Si le parcours est finalisé et la manche lancée, le Joueur 1 peut continuer ; sinon mise en pause ou réinitialisation propre ; reconnexion automatique du navigateur | F0 |
| **FC5 : Protéger la carte dans un boîtier ergonomique** | Encombrement et protection mécanique | Boîtier imprimé 3D au format « Game Boy » (ni trop grand ni trop petit), écran protégé, accès libre aux commandes et au port USB | F1 |
| **FC6 : S'alimenter en filaire** | Alimentation électrique initiale | Fonctionnement stable via le port USB de la console | F0 |
| **FC7 : Devenir autonome en énergie** | Alimentation embarquée (évolution souhaitée) | Intégration ultérieure d'une batterie ou de piles dans le boîtier si le volume et le schéma le permettent | F3 |