# Projet de Conception Orientée Objets de réseau électrique

## Prérequis

- `g++` (C++17)
- `make`
- `SFML 3.1` (interface graphique)
- `GoogleTest` (tests unitaires)

## Compilation et exécution

```bash
make        # compilation
make run    # lancer la simulation
make test   # lancer les tests
make clean  # supprimer les fichiers compilés
```

## Structure du projet

- `data/` : fichiers d'entrée (`reseau.txt`, `scenario.csv`)
- `include/pg/` : headers (`.hpp` et `.inc`)
- `src/` : sources C++ (`.cpp`)
- `tests/` : tests unitaires