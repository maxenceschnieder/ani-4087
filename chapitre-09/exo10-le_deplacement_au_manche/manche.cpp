#include <iostream>
#include <string>

int main() {
    long long v = 0, t = 0;
    std::cin >> v >> t;

    // Avant et droite de la tete au sol, pour chaque lacet (x, z).
    const long long avantX[4] = {0, -1, 0, 1};
    const long long avantZ[4] = {-1, 0, 1, 0};
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};

    // Le decalage du joueur : on deplace le monde, jamais la pose de la tete.
    long long decalageX = 0;
    long long decalageZ = 0;
    long long diagonales = 0;

    for (long long image = 1; image <= t; ++image) {
        long long k = 0, n = 0;
        std::cin >> k >> n;
        k = ((k % 4) + 4) % 4;

        long long x = 0;
        long long y = 0;
        for (long long j = 0; j < n; ++j) {
            std::string fleche;
            std::cin >> fleche;
            if (fleche == "F_DROITE") {
                x += 1;
            } else if (fleche == "F_GAUCHE") {
                x -= 1;
            } else if (fleche == "F_HAUT") {
                y += 1;
            } else if (fleche == "F_BAS") {
                y -= 1;
            }
        }

        decalageX += v * (y * avantX[k] + x * droiteX[k]);
        decalageZ += v * (y * avantZ[k] + x * droiteZ[k]);
        if (x != 0 && y != 0) {
            ++diagonales;
        }
        std::cout << image << " " << x << "," << y << " " << decalageX << " " << decalageZ << "\n";
    }

    std::cout << "DECALAGE " << decalageX << " " << decalageZ << "\n";
    std::cout << "DIAGONALES " << diagonales << "\n";
    return 0;
}
