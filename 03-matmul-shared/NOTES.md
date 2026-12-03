# 03 - Notes : hiérarchie mémoire et lectures redondantes

## Hiérarche mémoire du GPU

Plus une mémoire est proche du coeur de calcul, plus elle est rapide, mais plus elle est petite.

| Mémoire | Où | Visible par | Taille | Vitesse |
|---|---|---|---|---|
| Registres | Dans le coeur | Un seul thread | Minuscule | La plus rapide |
| LDS (mémoire partagée) | Sur la puce | Tous les threads d'un même bloc | ~64 Ko par bloc | Rapide |
| VRAM (mémoire globale) | Hors de la puce | Tous les threads | 16 Go (RX 9070) | Lente (centaines de cycles) |

- **Registres** : les variables locales d'un kernel (`row`, `col`, `s`...).
- **LDS** (*Local Data Share*) : nom AMD de la mémoire partagée. Déclarée avec `__shared__`.
- **Mémoire globale** : ce qu'on alloue avec `hipMalloc`.

Entre les registres et la VRAM, les lectures globales passent par des caches automatiques :

L0/L1 (proches des coeurs) → L2 (partagé) → Infinity Cache (64 Mo sur RX 9070) → VRAM.

La LDS n'est pas sur ce chemin : c'est une zone de travail à côté des caches, remplie explicitement par le code (lecture globale, puis écriture en LDS).

## Lectures redondantes dans la matmul naïve

Rappel : C(i, j) = ligne i de A $\times$ colonne j de B.

Un thread fait **2K lectures** en mémoire globale (une dans `A`, une dans `B` par tour de boucle) et **1 écriture** (`c[row * n + col] = s`). La variable `s` reste dans un registre.

Problème :
- tous les threads d'une même **ligne** de C relisent la même ligne de A,
- tous les threads d'une même **colonne** de C relisent la même colonne de B.

Exemple avec M = 100, K = 70, N = 50 :

| | Calcul | Résultat |
|---|---|---|
| Lectures faites par le kernel | $2K \times M \times N$ | 700 000 |
| Valeurs distinctes dans A et B | $M \times K + K \times N$ | 10 500 |

Chaque valeur est lue environ **67 fois**. Pour des matrices 4096 x 4096, ce serait ~4096 fois.

## L'idée de la mémoire partagée

Un bloc de 16 $\times$ 16 threads calcule un carré de 16 $\times$ 16 cases de C.
Il n'a besoin que de **16 lignes de A** et **16 colonnes de B**.

→ Les threads du bloc chargent ces données **une seule fois** depuis la VRAM vers la LDS, puis chacun les relit dans la LDS (rapide) au lieu de retourner en VRAM.