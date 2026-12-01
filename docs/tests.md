---
layout: default
nav_order: 7
title: Tests et résultats
---

# Tests et résultats

Cette page regroupe les protocoles de validation matérielle et logicielle du projet **WormBoy**, depuis les premiers essais unitaires sur breadboard jusqu'à la vérification des exigences fonctionnelles (`C1`–`C8`) et réseau (`N1`–`N7`) sur la console soudée.

## Synthèse

### 1. Validation matérielle et intégration (TD — Breadboard)

| Test | Attendu | Mesuré / Observé | Validé |
|---|---|---|---|
| **Bouton poussoir (`D5`)** | `HIGH` au repos (`INPUT_PULLUP`), `LOW` à l'appui | `HIGH` permanent au 1er essai (erreur de broche `D`), puis bascule nette `HIGH`/`LOW` après correction sur `D5` | ✅ |
| **Joystick analogique (`D0`, `D1`, `D2`)** | Plage ADC 12 bits (`0`–`4095`), centre `2048`, zone morte `300`, sortie dans `[-1 ; 1]` | Valeurs stabilisées à `0` au repos et normalisées entre `-1` et `1` dans le moniteur série | ✅ |
| **Buzzer passif (`D3`)** | Identification du type et émission sonore | Restitution de la gamme *do-ré-mi-fa-sol* (confirme un buzzer passif piloté en fréquence) | ✅ |
| **Écran TFT couleur (SPI)** | Initialisation SPI et affichage graphique | Affichage net de « PONG », d'une balle bleue immobile et d'une barre blanche immobile | ✅ |
| **Intégration des 4 modules** | Fonctionnement simultané sans conflit de broches ni blocage | Bip unique par appui bouton, affichage PONG stable et flux joystick continu sur le port série | ✅ |

### 2. Matrice des exigences du projet (Console soudée & Snake multijoueur)

| Exigence | Critère | Niveau attendu | Mesuré | Validé |
|---|---|---|---|---|
| **C1** | Déplacement du serpent | Avance case par case à cadence régulière, dirigé en 4 directions au joystick | — | ⏳ |
| **C2** | Contrainte de direction | Demi-tour direct sur lui-même impossible | — | ⏳ |
| **C3** | Nourriture et croissance | Apparition sur case libre, croissance du serpent et incrémentation du score | — | ⏳ |
| **C4** | Conditions de défaite | Arrêt immédiat en cas de collision avec un mur, un obstacle ou le corps du serpent | — | ⏳ |
| **C5** | Machine à états (FSM) | États attente, partie et fin gérés proprement avec enchaînement de manches | — | ⏳ |
| **C6** | Stabilité d'affichage | Aucun scintillement (rafraîchissement partiel uniquement) | — | ⏳ |
| **C7** | Temps réel non bloquant | Aucun `delay()` dans la boucle principale (jeu, écran et réseau simultanés) | — | ⏳ |
| **C8** | Support matériel final | Démonstration complète réalisée sur la carte PCB soudée (hors breadboard) | — | ⏳ |
| **N1** | Point d'accès autonome | Réseau Wi-Fi créé par la console servant la page du Joueur 2 sans Internet | — | ⏳ |
| **N2** | Communication temps réel | Échanges bidirectionnels par WebSocket entre console et navigateur | — | ⏳ |
| **N3** | Rôle asymétrique Joueur 2 | Placement d'obstacles depuis le smartphone modifiant réellement la partie | — | ⏳ |
| **N4** | Retour d'information J2 | Affichage en temps réel de la phase de jeu et du score sur la page web | — | ⏳ |
| **N5** | Arbitrage par la console | Validation systématique des messages reçus et rejet sans plantage des trames invalides | — | ⏳ |
| **N6** | Gestion des déconnexions | Poursuite si parcours finalisé en cours de manche (sinon pause/reset) + reconnexion auto | — | ⏳ |
| **N7** | Documentation protocole | Liste, format et sens des messages WebSocket rédigés avant implémentation | — | ⏳ |
| **FC5** | Protection mécanique | Boîtier imprimé 3D format « Game Boy » protégeant l'écran et la carte soudée | En cours d'impression | ⏳ |
| **FC6 / FC7** | Alimentation | Fonctionnement stable en USB (F0) ; intégration batterie/piles si possible (F3) | — | ⏳ |

---

## Tests unitaires des modules sur breadboard

### Test 1 : Bouton poussoir (`D5`) et diagnostic de brochage

**Critère visé :** Lire un état logique `HIGH` (`1`) au repos via la résistance de tirage interne (`INPUT_PULLUP`) et `LOW` (`0`) lors d'un appui franc.

**Méthode :** Câbler le bouton entre la broche `D5` de la XIAO ESP32-S3 et la masse `GND`, puis observer l'état retourné dans le moniteur série sur 10 appuis successifs.

**Résultat et incident résolu :**
* **Essai 1 (Échec ❌) :** La lecture restait bloquée en permanence à `HIGH` lors de l'appui. Le diagnostic a montré une erreur de câblage physique : le fil signal avait été inséré sur un mauvais port `D` de la breadboard par rapport au numéro déclaré dans le firmware.
* **Essai 2 (Validé ✅) :** Après déplacement du fil sur la broche `D5`, les 10 appuis ont provoqué une bascule franche de `HIGH` à `LOW` sans état flottant au relâchement.

### Test 2 : Calibration et normalisation du joystick (`D0`, `D1`, `D2`)

**Critère visé :** Convertir les mesures brutes de l'ADC 12 bits ($$x_{\text{brut}} \in [0\,;\,4095]$$) en une consigne symétrique normalisée dans $$[-1\,;\,1]$$, insensible au bruit mécanique au repos.

**Méthode :** Relever la position centrale au repos sur les axes `VRx` (`D0`) et `VRy` (`D1`), appliquer une zone morte (*dead zone*) autour du centre, puis pousser le stick jusqu'aux quatre butées mécaniques.

**Paramètres retenus :**
* Centre au repos : $$x_0 = 2048$$
* Zone morte : $$\Delta = 300$$ (toute mesure vérifiant $$\lvert x_{\text{brut}} - 2048 \rvert \le 300$$ renvoie $$0$$)

**Résultat :** Validé ✅. Au repos, la sortie reste parfaitement stable à `0` malgré les légères fluctuations analogiques ; aux extrémités, la fonction de normalisation atteint proprement `-1` et `1`.

### Test 3 : Identification du buzzer (`D3`)

**Critère visé :** Vérifier le câblage sur `D3` (broche réservée temporairement au buzzer durant les TD avant son affectation au bus I2C sur la carte finale) et déterminer la nature du composant.

**Méthode :** Envoyer une séquence de fréquences musicales (*do-ré-mi-fa-sol*) sur la broche `D3`.

**Résultat :** Validé ✅. Les différentes hauteurs de notes sont restituées distinctement, ce qui confirme qu'il s'agit d'un **buzzer passif** nécessitant un pilotage en fréquence (PWM / `tone()`).

### Test 4 : Écran TFT couleur sur bus SPI

**Critère visé :** Valider le câblage SPI (`SCK = D9`, `MOSI = D10`, `DC = D8`, `RESET = D7`, `CS = GND`, rétroéclairage `LED = 3V3`) et l'affichage d'éléments graphiques de base.

**Méthode :** Téléverser le programme minimal d'initialisation graphique et vérifier la lisibilité et la stabilité de l'image.

**Résultat :** Validé ✅. L'écran s'allume immédiatement et affiche le titre « PONG », une balle bleue immobile ainsi qu'une barre blanche immobile.

![Test de l'écran TFT SPI affichant PONG](assets/images/test-ecran-pong.jpeg)

---

## Test d'intégration : les 4 modules simultanés

**Critère visé :** Vérifier que le bouton, le joystick, le buzzer et l'écran fonctionnent ensemble sur la même carte XIAO ESP32-S3 sans conflit de broches ni ralentissement.

**Méthode :** Réunir les quatre composants sur la breadboard sous une alimentation commune `3V3` / `GND` et exécuter le firmware unifié pendant plusieurs minutes d'interactions simultanées (mouvements du joystick + appuis sur le bouton).

**Résultat :** Validé ✅ :
* **Buzzer et bouton :** chaque appui **unique** sur le bouton déclenche un seul bip sonore net (pas de répétition involontaire tant que le bouton reste maintenu).
* **Écran SPI :** l'affichage « PONG » (balle bleue et barre immobile) reste parfaitement fixe, sans artefact ni scintillement lors des sollicitations des autres entrées.
* **Joystick et port série :** les coordonnées calibrées continuent d'être transmises en parallèle dans le moniteur série sans blocage.

![Montage complet des 4 modules sur breadboard](assets/images/breadboard-4-modules.jpeg)

---

## Tests à venir (Carte soudée, Snake et réseau)

{: .a_modifier }
> À compléter lors des prochains jalons :
> - **TD4 (Carte soudée) :** tests de continuité, vérification de l'absence de court-circuit avant mise sous tension, puis re-validation de Pong sur le PCB final.
> - **Jalon 1 (Snake solo) :** validation des exigences `C1` à `C7` (grille, non-demi-tour, croissance, collisions, FSM, rafraîchissement partiel).
> - **Jalons 2 à 4 (Multijoueur & robustesse) :** mesure de latence WebSocket, validation de l'arbitrage serveur (`N5`), tests de déconnexion/reconnexion du smartphone (`N6`) et export éventuel de courbes CSV :
>
> `{% raw %}{% include graphique.html csv="assets/data/mesures.csv" titre="Titre du graphique" y="Grandeur mesurée" %}{% endraw %}`