#include <iostream>

int main() {
    long long vmax = 1, f = 0, pf = 1, po = 1, hz = 1, n = 0;
    std::cin >> vmax >> f >> pf >> po >> hz >> n;

    long long c = 0;
    long long maximum = 0;
    long long assombries = 0;

    for (long long i = 1; i <= n; ++i) {
        long long vitesse = 0;
        std::cin >> vitesse;
        if (vitesse > vmax) {
            vitesse = vmax;
        }
        const long long cible = f * vitesse / vmax;

        // La fermeture avance par paliers, sans jamais depasser la cible.
        if (cible > c) {
            c += pf;
            if (c > cible) {
                c = cible;
            }
        } else if (cible < c) {
            c -= po;
            if (c < cible) {
                c = cible;
            }
        }

        if (c > maximum) {
            maximum = c;
        }
        if (c > 0) {
            ++assombries;
        }
        std::cout << i << " " << cible << " " << c << "\n";
    }

    // Nombre d'images arrondi a l'entier superieur.
    const long long imagesFermeture = (f + pf - 1) / pf;
    const long long imagesOuverture = (f + po - 1) / po;
    std::cout << "FERMETURE " << imagesFermeture << " IMAGES " << (imagesFermeture * 1000 / hz) << " MS\n";
    std::cout << "OUVERTURE " << imagesOuverture << " IMAGES " << (imagesOuverture * 1000 / hz) << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << "\n";
    return 0;
}
