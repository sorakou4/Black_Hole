# Black Hole Simulation (SDL3)

Une simulation 2D interactive de la déviation de la lumière par un trou noir (lentille gravitationnelle), développée en **C++** avec **SDL3**.

---

## Présentation

Ce programme modélise la trajectoire de rayons lumineux traversant le champ gravitationnel d'un trou noir :
- **Déviation de la lumière :** Courbure des rayons par la gravité.
- **Horizon des événements :** Absorption définitive des rayons trop proches.
- **Mise en orbite :** Visualisation des rayons piégés en orbite (ils apparaissent en jaune).
- **Rendu dynamique :** Effet de traînée dégradée sur le parcours des rayons.

---

## Lancement rapide (Exécutable)

Pour exécuter directement le projet sans le compiler (nécessite la DLL `SDL3.dll` au même endroit sous Windows) :

1. Télécharge ou clone le dépôt.
2. Lance l'exécutable **`Black Hole.exe`** (ou double-clique dessus).

---

## Compilation à partir des sources

### Prérequis
- Compilateur C++ (`g++`)
- Bibliothèque **SDL3**

### Commande de compilation (Windows / MinGW) :
```bash
g++ Screen-view.cpp -lSDL3 -mwindows -o "Black Hole"
