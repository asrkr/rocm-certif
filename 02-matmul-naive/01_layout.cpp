#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    constexpr std::size_t nb_lignes = 3;
    constexpr std::size_t nb_colonnes = 4;

    std::vector<float> mat(nb_lignes * nb_colonnes);

    for (std::size_t i = 0; i < nb_lignes; i++) {
        for (std::size_t j = 0; j < nb_colonnes; j++) {
            mat[i * nb_colonnes + j] = static_cast<float>(10 * i + j);
        }
    }

    std::cout << "Affichage de la matrice :\n";
    for (std::size_t i = 0; i < nb_lignes; i++) {
        for (std::size_t j = 0; j < nb_colonnes; j++) {
            std::cout << mat[i * nb_colonnes + j] << " ";
        }
        std::cout << "\n";
    }

    std::cout << "Vue mémoire :\n";
    for (float x: mat) {
        std::cout << x << " ";
    }
    std::cout << "\n";

    return 0;
}