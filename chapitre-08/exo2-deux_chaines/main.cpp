#include <iostream>
#include <string>

int main() {
    long long n = 0;
    std::cin >> n;

    long long acceptees = 0;
    long long occupes = 0;
    long long gauche = 0;
    long long droit = 0;
    long long sansNom = 0;

    for (long long i = 0; i < n; ++i) {
        long long largeur = 0, hauteur = 0, images = 0, oeil = 0;
        std::string nom;
        std::cin >> largeur >> hauteur >> images >> oeil >> nom;
        const std::string affiche = (nom == "-") ? "SANS-NOM" : nom;

        // La taille se controle en premier.
        if (largeur == 0 || hauteur == 0) {
            std::cout << "REFUSEE " << affiche << " TAILLE\n";
            continue;
        }
        if (images == 0 || images > 4) {
            std::cout << "REFUSEE " << affiche << " IMAGES\n";
            continue;
        }

        ++acceptees;
        occupes += images;
        if (oeil == 0) {
            ++gauche;
        } else {
            ++droit;
        }
        if (nom == "-") {
            ++sansNom;
        }
        std::cout << "CHAINE " << affiche << " " << largeur << " " << hauteur << " " << images << " "
                  << (oeil == 0 ? "GAUCHE" : "DROIT") << "\n";
    }

    std::cout << "ACCEPTEES " << acceptees << "\n";
    // Chaque chaine acceptee reserve un tableau fixe de 4 emplacements.
    std::cout << "EMPLACEMENTS " << (4 * acceptees) << "\n";
    std::cout << "OCCUPES " << occupes << "\n";
    std::cout << "GAUCHE " << gauche << "\n";
    std::cout << "DROIT " << droit << "\n";
    std::cout << "SANS NOM " << sansNom << "\n";
    return 0;
}
