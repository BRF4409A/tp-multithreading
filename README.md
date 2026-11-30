# TP Multithreading — Architecture distribuée Python & C++

Ce dépôt met en place une architecture distribuée permettant de faire exécuter des calculs matriciels (`a @ x = b`) à des **Minions** (en Python ou en C++) pour un ou plusieurs **Boss**, via `multiprocessing.managers`, un proxy HTTP/JSON et la bibliothèque C++ **Eigen**.

## Structure du projet

```text
tp-multithreading/
├── CMakeLists.txt
├── low_level.cpp
├── pyproject.toml
├── README.md
└── src/
    └── tp_multithreading/
        ├── __init__.py
        ├── boss.py
        ├── manager.py
        ├── minion.py
        ├── proxy.py
        ├── task.py
        └── test_task.py
```

- `task.py` : classe `Task` générant un système linéaire aléatoire $A x = b$, le résolvant dans `work()`, et gérant la sérialisation JSON (`to_json()`, `from_json()`) et l'égalité (`__eq__`).
- `test_task.py` : tests unitaires vérifiant la résolution $A x = b$ et la sérialisation/désérialisation JSON.
- `manager.py` : serveur `QueueManager` exposant deux files partagées (`task_queue` et `result_queue`) sur `127.0.0.1:50000`.
- `minion.py` : client worker Python récupérant les tâches dans `task_queue` et renvoyant les résultats dans `result_queue`.
- `boss.py` : client envoyant 10 tâches dans `task_queue` et récupérant 10 résultats dans `result_queue`.
- `proxy.py` : passerelle HTTP (`127.0.0.1:8000`) exposant `task_queue` en `GET` et `result_queue` en `POST` au format JSON.
- `low_level.cpp` & `CMakeLists.txt` : client worker C++ utilisant **cpr**, **nlohmann/json**, **Eigen** et **OpenMP**.

## Utilisation

### 0. Lancer les tests unitaires
```bash
python -m uv run python -m unittest
```

### 1. Compiler le Minion C++
```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### 2. Exécuter la chaîne complète (Python + C++)

1. **Terminal 1 — Manager :**
   ```bash
   python -m uv run python -m tp_multithreading.manager
   ```
2. **Terminal 2 — Proxy HTTP :**
   ```bash
   python -m uv run python -m tp_multithreading.proxy
   ```
3. **Terminal 3 — Minion C++ :**
   ```bash
   .\build\low_level.exe
   ```
4. **Terminal 4 — Boss :**
   ```bash
   python -m uv run python -m tp_multithreading.boss
   ```

## Étude de performances (Eigen, OpenMP & Python)

Le binaire C++ intègre un mode benchmark (`./build/low_level --bench`) permettant de comparer les solveurs linéaires d'Eigen et l'impact du multithreading OpenMP.

### 1. Comparaison des solveurs Eigen (`size = 1000`, 20 threads)

| Solveur | Temps (s) | Erreur relative |
| :--- | :---: | :---: |
| `partialPivLu` | **0.0265** | `2.26e-13` |
| `fullPivLu` | 0.1250 | `1.24e-13` |
| `householderQr` | 0.0717 | `1.75e-14` |
| `colPivHouseholderQr` | 0.1137 | `2.74e-14` |
| *Python / NumPy (`np.linalg.solve`)* | *0.3032* | *~1e-13* |

- `partialPivLu` offre le meilleur compromis vitesse/précision : il est **4,7× plus rapide** que `fullPivLu` et **11× plus rapide** que NumPy sur une matrice $1000 \times 1000$, tout en conservant une précision proche de la limite machine.
- `householderQr` est environ 2,7× plus lent que `partialPivLu` mais améliore la précision numérique d'un ordre de grandeur.

### 2. Impact du multithreading OpenMP (`size = 2500`, `partialPivLu`)

| Threads OpenMP | Temps (s) | Speedup |
| :---: | :---: | :---: |
| 1 | 0.4850 | 1.00× |
| 2 | 0.3097 | 1.57× |
| 4 | 0.2244 | 2.16× |
| **8** | **0.1685** | **2.88×** |
| 12 | 0.1720 | 2.82× |
| 16 | 0.1686 | 2.88× |
| 20 | 0.1757 | 2.76× |

- Le parallélisme OpenMP divise le temps de résolution presque par 3 jusqu'à **8 threads** (`0.1685 s`, comparable à NumPy/OpenBLAS à `0.1819 s`).
- Au-delà de 8 threads, les performances plafonnent en raison de la bande passante mémoire, du coût de synchronisation des threads et de l'architecture hybride du processeur.

### 3. Goulot d'étranglement réseau / JSON

Sur de grandes matrices (ex. $2925 \times 2925$, soit ~8,5 millions de flottants), le calcul Eigen ne prend que `0.244 s`, tandis que l'aller-retour HTTP complet via `proxy.py` prend ~9 s : la sérialisation et le parsing JSON des matrices dominent largement le temps de calcul pur.

Utilisation de l'IA pour la maj de README.md
