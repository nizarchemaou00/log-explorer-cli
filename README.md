# logtool — Outil d'analyse de logs en ligne de commande

Un utilitaire CLI en C++17 pour analyser des fichiers de logs textuels. Il extrait des statistiques, filtre les entrées par date ou niveau de criticité, et exporte les résultats en CSV ou JSON.

## Fonctionnalités

- **Parsing de logs** — Lecture ligne par ligne avec extraction du timestamp, niveau et message
- **Statistiques** — Nombre total d'entrées, répartition par niveau, messages d'erreur les plus fréquents
- **Filtrage** — Par plage de dates, niveau exact, seuil de sévérité, ou mot-clé dans le message
- **Export** — Résultats exportables en JSON ou CSV (statistiques ou entrées filtrées)
- **Performance** — Traitement en flux (streaming), pas de chargement intégral en mémoire
- **Tests** — Suite de tests unitaires avec GoogleTest

## Format de log attendu

Chaque ligne doit respecter le format suivant :

```
[YYYY-MM-DD HH:MM:SS] LEVEL message
```

Niveaux reconnus : `DEBUG`, `INFO`, `WARNING` (ou `WARN`), `ERROR`, `FATAL`

Exemple :

```
[2024-03-01 08:00:01] INFO Application starting up
[2024-03-01 08:05:22] ERROR Failed to connect to cache server at redis:6379
[2024-03-01 08:25:01] FATAL Unable to write to /var/log/app.log - disk full
```

Les lignes ne respectant pas ce format sont ignorées (et comptabilisées).

## Compilation

### Prérequis

- Compilateur C++17 (GCC 8+, Clang 7+, MSVC 2019+)
- CMake 3.16+
- Connexion internet (pour le téléchargement automatique de GoogleTest)

### Instructions

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

L'exécutable `logtool` sera généré dans le dossier `build/`.

## Utilisation

```bash
./logtool [OPTIONS] <fichier_log>
```

### Options disponibles

| Option | Description |
|---|---|
| `--start=DATE` | Inclure les entrées à partir de cette date (`YYYY-MM-DD` ou `YYYY-MM-DD HH:MM:SS`) |
| `--end=DATE` | Inclure les entrées jusqu'à cette date |
| `--level=LEVEL` | Filtrer par niveau exact (`DEBUG`, `INFO`, `WARNING`, `ERROR`, `FATAL`) |
| `--min-level=LEVEL` | Filtrer par seuil minimum de sévérité |
| `--keyword=TEXT` | Ne garder que les entrées dont le message contient TEXT |
| `--out=FILE` | Exporter les résultats dans un fichier |
| `--format=FORMAT` | Format d'export : `json` (défaut) ou `csv` |
| `--export=MODE` | Quoi exporter : `stats` (défaut) ou `entries` |
| `--top=N` | Nombre de messages d'erreur fréquents à afficher (défaut : 10) |
| `--verbose` | Afficher les détails du traitement |
| `--help` | Afficher l'aide |

## Exemples

### Analyse complète d'un fichier

```bash
./logtool examples/sample.log
```

Sortie :

```
------------------------------------------------------------
  Log Analysis Report
------------------------------------------------------------
  Total entries analysed : 38
  Time range            : 2024-03-01 08:00:01  ->  2024-03-01 09:30:00

  Level breakdown:
    DEBUG      : 3
    INFO       : 20
    WARNING    : 5
    ERROR      : 9
    FATAL      : 1

  Top 8 most frequent error/fatal messages:
    1. (3x) Failed to connect to cache server at redis:6379
    2. (1x) Connection timeout to payment gateway (api.stripe.com)
    3. (1x) Disk space critically low on /var/log (95% used)
    4. (1x) Payment processing failed for order #1847
    5. (1x) Retry 1/3: payment gateway unreachable
    6. (1x) Retry 2/3: payment gateway unreachable
    7. (1x) Retry 3/3: payment gateway unreachable
    8. (1x) Unable to write to /var/log/app.log - disk full
------------------------------------------------------------
  Processed in 2 ms.
```

### Filtrer uniquement les erreurs

```bash
./logtool --level=ERROR examples/sample.log
```

### Filtrer par plage de dates et exporter en CSV

```bash
./logtool --start="2024-03-01 08:00:00" --end="2024-03-01 08:30:00" \
          --export=entries --format=csv --out=morning_errors.csv \
          examples/sample.log
```

### Exporter les statistiques en JSON

```bash
./logtool --min-level=WARNING --out=report.json examples/sample.log
```

### Rechercher par mot-clé

```bash
./logtool --keyword="payment" --verbose examples/sample.log
```

## Exécution des tests

```bash
cd build
ctest --output-on-failure
```

Ou directement :

```bash
./build/logtool_tests
```

## Architecture du projet

```
.
├── CMakeLists.txt          # Configuration de build (CMake + GoogleTest)
├── README.md
├── src/
│   ├── main.cpp            # Point d'entrée, orchestration
│   ├── cli.h / cli.cpp     # Parsing des arguments en ligne de commande
│   ├── log_entry.h         # Structure LogEntry et conversion des niveaux
│   ├── log_parser.h / .cpp # Lecture et parsing des fichiers de log
│   ├── filter.h / .cpp     # Filtrage par date, niveau, mot-clé
│   ├── statistics.h / .cpp # Calcul des statistiques (compteurs, top erreurs)
│   └── exporter.h / .cpp   # Export en CSV et JSON
├── tests/
│   ├── test_parser.cpp     # Tests du parsing de lignes et de fichiers
│   ├── test_filter.cpp     # Tests des filtres (date, niveau, mot-clé)
│   ├── test_statistics.cpp # Tests du calcul de statistiques
│   └── test_exporter.cpp   # Tests de l'export CSV/JSON
└── examples/
    ├── sample.log           # Fichier de log d'exemple (38 entrées)
    └── expected_output.json # Sortie attendue pour sample.log
```

## Choix techniques

- **C++17** — Utilisation de `std::optional`, `std::filesystem`, structured bindings
- **Regex** — Parsing des lignes de log via `<regex>` pour une extraction fiable des champs
- **Streaming** — Le fichier est lu ligne par ligne (`std::getline`), pas chargé entièrement en mémoire
- **GoogleTest** — Framework de test standard pour C++, récupéré automatiquement via CMake FetchContent
- **Pas de dépendances externes** — L'outil ne dépend que de la bibliothèque standard C++ (+ GoogleTest pour les tests)

## Performance

L'outil traite les fichiers en flux (streaming), ce qui permet d'analyser des fichiers volumineux sans consommation excessive de mémoire. Le temps de traitement est affiché à la fin de chaque exécution.

Pour un fichier de 37 entrées comme `sample.log`, le traitement s'effectue en moins de 5 ms.

## Licence

Projet réalisé dans un cadre pédagogique.
