# TP Multithreading — Architecture distribuée Python & C++

Ce dépôt met en place une architecture distribuée permettant de faire exécuter des tâches de calcul matriciel (`a @ x = b`) à des **Minions** (en Python ou en C++) pour un ou plusieurs **Boss**, en utilisant le module `multiprocessing.managers` de Python, un proxy HTTP/JSON et la bibliothèque C++ **Eigen**.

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

- `task.py` : crée la classe `Task` qui génère un problème mathématique aléatoire ($A x = b$), le résout dans `work()`, et gère la sérialisation JSON (`to_json()`, `from_json()`) ainsi que l'égalité (`__eq__`).
- `test_task.py` : tests unitaires vérifiant la résolution $A x = b$ et la sérialisation/désérialisation JSON.
- `manager.py` : gère le serveur `QueueManager` (`127.0.0.1:50000`) avec deux files partagées : `task_queue` pour les tâches à faire et `result_queue` pour les tâches terminées.
- `minion.py` : client worker Python qui récupère les tâches dans `task_queue`, les traite, puis les renvoie dans `result_queue`.
- `boss.py` : crée 10 tâches, les envoie dans `task_queue`, puis attend de recevoir 10 résultats dans `result_queue`.
- `proxy.py` : passerelle HTTP (`127.0.0.1:8000`) exposant `task_queue` en `GET` et `result_queue` en `POST` au format JSON.
- `low_level.cpp` & `CMakeLists.txt` : client worker C++ utilisant **cpr**, **nlohmann/json**, **Eigen** et **OpenMP**.

## Utilisation

### 0. Lancer les tests unitaires
```bash
python -m uv run python -m unittest discover -s src
```

### 1. Exécution 100 % Python (Manager + Minions Python + Boss)

1. **Terminal 1 — Serveur Manager :**
   ```bash
   python -m uv run python -m tp_multithreading.manager
   ```
2. **Terminal 2 (et suivants) — Un ou plusieurs Minions Python :**
   ```bash
   python -m uv run python -m tp_multithreading.minion
   ```
3. **Dernier terminal — Client Boss (à relancer pour chaque nouvelle demande) :**
   ```bash
   python -m uv run python -m tp_multithreading.boss
   ```

### 2. Exécution distribuée Python + C++ (Manager + Proxy + Minion C++ + Boss)

Compiler d'abord le Minion C++ :
```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Puis lancer la chaîne dans 4 terminaux :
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

## Résultats des tests fonctionnels

Dans l'ensemble des tests ci-dessous, le serveur `QueueManager` tourne dans le **Terminal 1** :
```text
> python -m uv run python manager.py
QueueManager  127.0.0.1:50000
```

### 1. Avec un seul Minion Python

Le Boss envoie les tâches à faire et le Minion les traite une par une en les renvoyant dans l'ordre d'arrivée au Boss.

**Terminal 2 (Minion) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 0 de taille 2470 ...
Minion : La tâche 0 est terminée en 0.243 s
Minion : Calcul de la tâche 1 de taille 2184 ...
Minion : La tâche 1 est terminée en 0.223 s
Minion : Calcul de la tâche 2 de taille 1189 ...
Minion : La tâche 2 est terminée en 0.185 s
Minion : Calcul de la tâche 3 de taille 2088 ...
Minion : La tâche 3 est terminée en 0.204 s
Minion : Calcul de la tâche 4 de taille 961 ...
Minion : La tâche 4 est terminée en 0.137 s
Minion : Calcul de la tâche 5 de taille 1162 ...
Minion : La tâche 5 est terminée en 0.040 s
Minion : Calcul de la tâche 6 de taille 2073 ...
Minion : La tâche 6 est terminée en 0.138 s
Minion : Calcul de la tâche 7 de taille 815 ...
Minion : La tâche 7 est terminée en 0.163 s
Minion : Calcul de la tâche 8 de taille 574 ...
Minion : La tâche 8 est terminée en 0.021 s
Minion : Calcul de la tâche 9 de taille 1221 ...
Minion : La tâche 9 est terminée en 0.113 s
```

**Terminal 3 (Boss) :**
```text
> python -m uv run python boss.py
Boss : Envoi de 10 tâches...
Boss : En attente des résultats des minions...
Boss : Résultat reçu pour la tâche 0 (de taille 2470) en 0.243 s
Boss : Résultat reçu pour la tâche 1 (de taille 2184) en 0.223 s
Boss : Résultat reçu pour la tâche 2 (de taille 1189) en 0.185 s
Boss : Résultat reçu pour la tâche 3 (de taille 2088) en 0.204 s
Boss : Résultat reçu pour la tâche 4 (de taille 961) en 0.137 s
Boss : Résultat reçu pour la tâche 5 (de taille 1162) en 0.040 s
Boss : Résultat reçu pour la tâche 6 (de taille 2073) en 0.138 s
Boss : Résultat reçu pour la tâche 7 (de taille 815) en 0.163 s
Boss : Résultat reçu pour la tâche 8 (de taille 574) en 0.021 s
Boss : Résultat reçu pour la tâche 9 (de taille 1221) en 0.113 s
```

### 2. Avec plusieurs Minions Python (3 Minions)

Le Boss envoie les tâches à faire et les Minions traitent chacun une tâche dans l'ordre d'arrivée puis la renvoient au Boss. Si une tâche est plus longue que les autres, elle n'est pas bloquante et les autres Minions peuvent continuer à répondre : le Boss peut donc recevoir les résultats dans le désordre.

**Terminal 2 (Minion 1) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 0 de taille 1987 ...
Minion : La tâche 0 est terminée en 1.978 s
Minion : Calcul de la tâche 3 de taille 470 ...
Minion : La tâche 3 est terminée en 3.029 s
Minion : Calcul de la tâche 4 de taille 2883 ...
Minion : La tâche 4 est terminée en 7.037 s
Minion : Calcul de la tâche 9 de taille 1514 ...
Minion : La tâche 9 est terminée en 0.886 s
```

**Terminal 3 (Minion 2) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 1 de taille 2456 ...
Minion : La tâche 1 est terminée en 4.971 s
Minion : Calcul de la tâche 6 de taille 817 ...
Minion : La tâche 6 est terminée en 3.380 s
Minion : Calcul de la tâche 8 de taille 2736 ...
Minion : La tâche 8 est terminée en 4.510 s
```

**Terminal 4 (Minion 3) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 2 de taille 1316 ...
Minion : La tâche 2 est terminée en 4.991 s
Minion : Calcul de la tâche 5 de taille 456 ...
Minion : La tâche 5 est terminée en 1.449 s
Minion : Calcul de la tâche 7 de taille 1885 ...
Minion : La tâche 7 est terminée en 5.731 s
```

**Terminal 5 (Boss) :**
```text
> python -m uv run python boss.py
Boss : Envoi de 10 tâches...
Boss : En attente des résultats des minions...
Boss : Résultat reçu pour la tâche 0 (de taille 1987) en 1.978 s
Boss : Résultat reçu pour la tâche 3 (de taille 470) en 3.029 s
Boss : Résultat reçu pour la tâche 2 (de taille 1316) en 4.991 s
Boss : Résultat reçu pour la tâche 1 (de taille 2456) en 4.971 s
Boss : Résultat reçu pour la tâche 5 (de taille 456) en 1.449 s
Boss : Résultat reçu pour la tâche 6 (de taille 817) en 3.380 s
Boss : Résultat reçu pour la tâche 4 (de taille 2883) en 7.037 s
Boss : Résultat reçu pour la tâche 7 (de taille 1885) en 5.731 s
Boss : Résultat reçu pour la tâche 9 (de taille 1514) en 0.886 s
Boss : Résultat reçu pour la tâche 8 (de taille 2736) en 4.510 s
```

### 3. Avec plusieurs Minions Python (3 Minions) et 2 Boss en même temps

Les deux Boss envoient leurs tâches en parallèle et les Minions les traitent au fur et à mesure. Chaque Boss reçoit bien 10 résultats, mais pas forcément ceux des tâches qu'il a lui-même envoyées, car les deux Boss piochent dans la même `result_queue`.

**Terminal 2 (Minion 1) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 0 de taille 2347 ...
Minion : La tâche 0 est terminée en 6.711 s
Minion : Calcul de la tâche 6 de taille 2352 ...
Minion : La tâche 6 est terminée en 6.415 s
Minion : Calcul de la tâche 9 de taille 600 ...
Minion : La tâche 9 est terminée en 2.487 s
Minion : Calcul de la tâche 1 de taille 1924 ...
Minion : La tâche 1 est terminée en 4.081 s
Minion : Calcul de la tâche 4 de taille 2924 ...
Minion : La tâche 4 est terminée en 6.898 s
Minion : Calcul de la tâche 7 de taille 2420 ...
Minion : La tâche 7 est terminée en 6.204 s
```

**Terminal 3 (Minion 2) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 1 de taille 848 ...
Minion : La tâche 1 est terminée en 1.493 s
Minion : Calcul de la tâche 3 de taille 853 ...
Minion : La tâche 3 est terminée en 4.785 s
Minion : Calcul de la tâche 4 de taille 2223 ...
Minion : La tâche 4 est terminée en 4.140 s
Minion : Calcul de la tâche 7 de taille 1592 ...
Minion : La tâche 7 est terminée en 2.950 s
Minion : Calcul de la tâche 0 de taille 2139 ...
Minion : La tâche 0 est terminée en 6.435 s
Minion : Calcul de la tâche 3 de taille 1831 ...
Minion : La tâche 3 est terminée en 5.756 s
Minion : Calcul de la tâche 6 de taille 2165 ...
Minion : La tâche 6 est terminée en 5.358 s
Minion : Calcul de la tâche 9 de taille 336 ...
Minion : La tâche 9 est terminée en 1.900 s
```

**Terminal 4 (Minion 3) :**
```text
> python -m uv run python minion.py
Minion prêt, en attente de tâches...
Minion : Calcul de la tâche 2 de taille 2034 ...
Minion : La tâche 2 est terminée en 6.405 s
Minion : Calcul de la tâche 5 de taille 2409 ...
Minion : La tâche 5 est terminée en 6.435 s
Minion : Calcul de la tâche 8 de taille 2943 ...
Minion : La tâche 8 est terminée en 6.701 s
Minion : Calcul de la tâche 2 de taille 1777 ...
Minion : La tâche 2 est terminée en 5.212 s
Minion : Calcul de la tâche 5 de taille 1254 ...
Minion : La tâche 5 est terminée en 3.872 s
Minion : Calcul de la tâche 8 de taille 2285 ...
Minion : La tâche 8 est terminée en 4.298 s
```

**Terminal 5 (Boss 1) :**
```text
> python -m uv run python boss.py
Boss : Envoi de 10 tâches...
Boss : En attente des résultats des minions...
Boss : Résultat reçu pour la tâche 1 (de taille 848) en 1.493 s
Boss : Résultat reçu pour la tâche 3 (de taille 853) en 4.785 s
Boss : Résultat reçu pour la tâche 2 (de taille 2034) en 6.405 s
Boss : Résultat reçu pour la tâche 0 (de taille 2347) en 6.711 s
Boss : Résultat reçu pour la tâche 4 (de taille 2223) en 4.140 s
Boss : Résultat reçu pour la tâche 6 (de taille 2352) en 6.415 s
Boss : Résultat reçu pour la tâche 9 (de taille 600) en 2.487 s
Boss : Résultat reçu pour la tâche 0 (de taille 2139) en 6.435 s
Boss : Résultat reçu pour la tâche 3 (de taille 1831) en 5.756 s
Boss : Résultat reçu pour la tâche 5 (de taille 1254) en 3.872 s
```

**Terminal 6 (Boss 2) :**
```text
> python -m uv run python boss.py
Boss : Envoi de 10 tâches...
Boss : En attente des résultats des minions...
Boss : Résultat reçu pour la tâche 5 (de taille 2409) en 6.435 s
Boss : Résultat reçu pour la tâche 7 (de taille 1592) en 2.950 s
Boss : Résultat reçu pour la tâche 8 (de taille 2943) en 6.701 s
Boss : Résultat reçu pour la tâche 1 (de taille 1924) en 4.081 s
Boss : Résultat reçu pour la tâche 2 (de taille 1777) en 5.212 s
Boss : Résultat reçu pour la tâche 4 (de taille 2924) en 6.898 s
Boss : Résultat reçu pour la tâche 6 (de taille 2165) en 5.358 s
Boss : Résultat reçu pour la tâche 9 (de taille 336) en 1.900 s
Boss : Résultat reçu pour la tâche 8 (de taille 2285) en 4.298 s
Boss : Résultat reçu pour la tâche 7 (de taille 2420) en 6.204 s
```

### 4. Chaîne complète avec le Minion C++ (via Proxy HTTP)

Le Minion C++ récupère les tâches en JSON via `GET` sur `proxy.py`, résout le système avec Eigen (OpenMP actif sur 20 threads), puis renvoie la tâche résolue via `POST`.

**Terminal 2 (Proxy HTTP) :**
```text
> python -m uv run python proxy.py
127.0.0.1 - - [30/Nov/2026 14:25:26] "GET / HTTP/1.1" 200 -
127.0.0.1 - - [30/Nov/2026 14:25:26] "POST / HTTP/1.1" 200 -
127.0.0.1 - - [30/Nov/2026 14:25:26] "GET / HTTP/1.1" 200 -
127.0.0.1 - - [30/Nov/2026 14:25:35] "POST / HTTP/1.1" 200 -
...
```

**Terminal 3 (Minion C++) :**
```text
> .\build\low_level.exe
Minion C++ pret (threads Eigen : 20), en attente de taches sur [http://127.0.0.1:8000](http://127.0.0.1:8000)...
[Minion C++] Calcul de la tache 0 (taille 383)...
[Minion C++] Tache 0 terminee en 0.0041515 s.
[Minion C++] Calcul de la tache 1 (taille 2925)...
[Minion C++] Tache 1 terminee en 0.243856 s.
[Minion C++] Calcul de la tache 2 (taille 1352)...
[Minion C++] Tache 2 terminee en 0.0506984 s.
[Minion C++] Calcul de la tache 3 (taille 2534)...
[Minion C++] Tache 3 terminee en 0.180062 s.
[Minion C++] Calcul de la tache 4 (taille 360)...
[Minion C++] Tache 4 terminee en 0.0052951 s.
[Minion C++] Calcul de la tache 5 (taille 1230)...
[Minion C++] Tache 5 terminee en 0.0354773 s.
[Minion C++] Calcul de la tache 6 (taille 1528)...
[Minion C++] Tache 6 terminee en 0.057839 s.
[Minion C++] Calcul de la tache 7 (taille 2596)...
[Minion C++] Tache 7 terminee en 0.192243 s.
[Minion C++] Calcul de la tache 8 (taille 2556)...
[Minion C++] Tache 8 terminee en 0.188647 s.
[Minion C++] Calcul de la tache 9 (taille 2314)...
[Minion C++] Tache 9 terminee en 0.152994 s.
```

**Terminal 4 (Boss) :**
```text
> python -m uv run python boss.py
Boss : Envoi de 10 tâches...
Boss : En attente des résultats des minions...
Boss : Résultat reçu pour la tâche 0 (de taille 383) en 0.004 s
Boss : Résultat reçu pour la tâche 1 (de taille 2925) en 0.244 s
Boss : Résultat reçu pour la tâche 2 (de taille 1352) en 0.051 s
Boss : Résultat reçu pour la tâche 3 (de taille 2534) en 0.180 s
Boss : Résultat reçu pour la tâche 4 (de taille 360) en 0.005 s
Boss : Résultat reçu pour la tâche 5 (de taille 1230) en 0.035 s
Boss : Résultat reçu pour la tâche 6 (de taille 1528) en 0.058 s
Boss : Résultat reçu pour la tâche 7 (de taille 2596) en 0.192 s
Boss : Résultat reçu pour la tâche 8 (de taille 2556) en 0.189 s
Boss : Résultat reçu pour la tâche 9 (de taille 2314) en 0.153 s
```

## Étude de performances (Eigen, OpenMP & Python)

Le binaire C++ intègre un mode benchmark (`.\build\low_level.exe --bench`) permettant de comparer les solveurs linéaires d'Eigen et l'impact du multithreading OpenMP.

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

---

*Utilisation de l'IA pour la mise à jour de `README.md`. et ça mise au propre*
