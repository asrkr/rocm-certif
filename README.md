# rocm-certif

Mon parcours d'apprentissage de la programmation GPU sur AMD avec **ROCm / HIP**, pour préparer la **ROCm Certification Associate** de l'AMD AI DevDay Paris (12 décembre 2026).

Je pars du C/C++ de base et j'avance jusqu'à l'optimisation et au profiling de kernels GPU. Chaque dossier numéroté correspond à une étape, avec son code et ses notes.

## Objectifs

- Revoir les bases du C et du C++ (pointeurs, mémoire, références, classes, STL)
- Comprendre le modèle d'exécution GPU (threads, blocs, grille, hiérarchie mémoire)
- Écrire, mesurer et optimiser des kernels HIP
- Profiler avec les outils ROCm (`rocprofv3`)
- Porter du code CUDA vers HIP (`hipify`)
- Faire le lien avec PyTorch sur ROCm

## Environnement

| Élément | Version |
|---|---|
| GPU | AMD Radeon RX 9070 (gfx1201, RDNA 4) |
| OS | Ubuntu 26.04 LTS |
| ROCm | 10.2.0 |
| Compilateur | `hipcc` (HIP 7.17) |
| PyTorch | 2.14.0+rocm10.2.0 |
| Éditeur | VSCodium + clangd |

## Structure

```
rocm-certif/
├── 00-intro-c-cpp/         # (Ré)introduction au C et au C++, sans GPU
├── 01-vecadd/              # Premier kernel HIP : addition de vecteurs
├── 02-matmul-naive/        # Multiplication de matrices naïve
├── 03-matmul-shared/       # Tiling avec la mémoire partagée (__shared__)
│   └── NOTES.md            # Hiérarchie mémoire, lectures redondantes, tiling
├── 04-timing/              # Mesure de performance avec hipEvent
├── 05-profiling/           # Profiling avec rocprofv3
├── 06-hipify/              # Portage CUDA → HIP
├── include/                # En-têtes partagées entre les étapes
│   ├── gpu_buffer.hpp      # GpuBuffer (mémoire GPU en RAII)
│   └── hip_check.hpp       # Macro HIP_CHECK
├── .clangd                 # Règles d'autocomplétion clangd
├── compile_flags.txt       # Configuration clangd
└── README.md
```

Les binaires sont produits dans un sous-dossier `build/` de chaque étape et ne sont pas versionnés.

## Compilation

**C (dossier 00)** : warnings, infos de débogage et détection des erreurs mémoire

```bash
gcc -Wall -Wextra -g -fsanitize=address 00-intro-c-cpp/fichier.c -o 00-intro-c-cpp/build/fichier
```

**C++ (dossier 00)** :

```bash
g++ -std=c++20 -Wall -Wextra -g -fsanitize=address 00-intro-c-cpp/fichier.cpp -o 00-intro-c-cpp/build/fichier
```

| Option | Rôle |
|---|---|
| `-Wall -Wextra` | Active la plupart des avertissements |
| `-g` | Informations de débogage (numéros de ligne dans les rapports) |
| `-fsanitize=address` | AddressSanitizer : détecte fuites, double free, accès hors limites |
| `-std=c++20` | Version du standard C++ |

**HIP (dossiers 01 et suivants)** :

```bash
hipcc --offload-arch=gfx1201 -Wall -Wextra -g -I include dossier/fichier.cpp -o dossier/build/fichier
```

Les commandes se lancent à la racine du repo.

> ⚠️ Compiler HIP **hors du venv PyTorch** (`deactivate`) ou appeler `/usr/bin/hipcc` : le `hipcc` du venv ne trouve pas les bibliothèques ROCm du device.

## clangd et `compile_flags.txt`

Le fichier `.clangd` à la racine désactive l'ajout automatique de `#include` par clangd lors de l'autocomplétion (`HeaderInsertion: Never`).

`compile_flags.txt` n'est lu que par **clangd** (analyse dans l'éditeur), jamais par les compilateurs. clangd utilise le fichier le plus proche en remontant les dossiers :

- la racine contient la config HIP (`-x hip`, `--offload-arch=gfx1201`, `--rocm-path=...`, `-nogpulib`, `-Iinclude`) utilisée par défaut,
- `00-intro-c-cpp/` a son propre fichier (`-Wall -Wextra`), pour que les `.c` soient analysés comme du C et les `.cpp` comme du C++. 

## Avancement

- [x] 00 — Intro C/C++
    - [x] Pointeurs, passage par adresse, tableaux
    - [x] malloc / free
    - [x] C++ : références, new/delete, std::vector
    - [x] Classes et RAII
- [x] 01 — Addition de vecteurs
    - [x] Modèle d'exécution : kernel, threads, blocs, grille
    - [x] Mémoire host/device : hipMalloc, hipMemcpy, hipFree
    - [x] Kernel vecadd complet et vérification
    - [x] Vérification d'erreurs (HIP_CHECK)
    - [x] GpuBuffer en RAII
- [x] 02 — Matmul naïve
    - [x] Stockage d'une matrice en mémoire
    - [x] Matmul de référence sur CPU
    - [x] Grille et blocs 2D
    - [x] Kernel matmul naïf (un thread par élément)
    - [x] Vérification GPU vs CPU avec tolérance
    - [x] Tailles non multiples du bloc et matrices non-carrées
- [ ] 03 — Matmul avec mémoire partagée
    - [x] Hiérarchie mémoire : registres, mémoire partagée (LDS) et globale
    - [x] Lectures redondantes dans la matmul naïve
    - [x] Principe du tiling (découpage en tuiles)
    - [x] `__shared__` et `__syncthreads()`
    - [x] Kernel matmul tilé
    - [ ] Vérification vs CPU (tailles non multiples de la tuile)
- [ ] 04 — Timing avec hipEvent
- [ ] 05 — Profiling rocprofv3
- [ ] 06 — hipify

### Contenu du dossier 00

| Fichier | Notion |
|---|---|
| `01_pointeurs.c` | Adresse (`&`), déréférencement (`*`) |
| `02_swap.c` | Passage par adresse |
| `03_tableaux.c` | Tableaux, arithmétique des pointeurs, `sizeof` |
| `04_malloc.c` | Allocation sur le tas, fuite détectée par ASan |
| `05_references.cpp` | Références C++ |
| `06_new_delete.cpp` | `new[]` / `delete[]` |
| `07_vector.cpp` | `std::vector`, boucles par valeur et par référence |
| `08_raii.cpp` | Classe RAII, copie interdite (double free) |

### Contenu du dossier 01

| Fichier | Notion |
|---|---|
| `01_hello.cpp` | Premier kernel, `threadIdx`, `blockIdx`, `blockDim`, indice global |
| `02_memcpy.cpp` | Aller-retour host/device (`hipMalloc`, `hipMemcpy`, `hipFree`) |
| `03_vecadd.cpp` | Kernel vecadd, nombre de blocs arrondi au-dessus, garde `if (i < n)` |
| `04_erreurs.cpp` | Lecture d'un `hipError_t` avec `hipGetErrorString` |
| `05_hip_check.cpp` | Macro `HIP_CHECK` (fichier et ligne de l'erreur) |
| `06_gpubuffer.cpp` | Mémoire GPU en RAII avec `GpuBuffer` |

### Contenu du dossier 02

| Fichier | Notion |
|---|---|
| `01_layout.cpp` | Matrice stockée en row-major, indice `i * nb_colonnes + j` |
| `02_matmul_cpu.cpp` | Matmul de référence sur CPU : (A : MxK, B : KxN) |
| `03_grid2d.cpp` | Grille et blocs 2D avec `dim3`, calcul de `row` / `col` |
| `04_matmul_gpu.cpp` | Kernel matmul naïf, grille arrondie au-dessus, vérification avec tolérance |

## Ressources

- [Documentation ROCm](https://rocm.docs.amd.com/)
- [HIP Programming Guide](https://rocm.docs.amd.com/projects/HIP/en/latest/)
- [rocprofv3](https://rocm.docs.amd.com/projects/rocprofiler-sdk/en/latest/)