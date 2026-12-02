#include <iostream>
#include <string>

int main() {
    std::string source;
    long long w = 0, h = 0;
    std::cin >> source >> w >> h;
    if (source == "SIM") {
        // Le simulateur recommande une moitie de fenetre par oeil.
        w = w / 2;
    }

    long long a = 0, b = 0, budget = 0;
    std::cin >> a >> b >> budget;

    long long n = 0;
    std::cin >> n;

    std::cout << "RECOMMANDE " << w << " " << h << "\n";

    bool trouvee = false;
    long long meilleure = 0;
    for (long long i = 0; i < n; ++i) {
        long long s = 0;
        if (!(std::cin >> s)) {
            break;
        }
        if (s < 20) {
            s = 20;
        }
        if (s > 200) {
            s = 200;
        }

        long long largeur = w * s / 100;
        long long hauteur = h * s / 100;
        if (largeur < 64) {
            largeur = 64;
        }
        if (hauteur < 64) {
            hauteur = 64;
        }

        const long long p = largeur * hauteur;
        const long long gpu = a + b * p / 1000000;
        const bool ok = gpu <= budget;

        std::cout << s << " " << largeur << " " << hauteur << " " << p << " " << gpu
                  << (ok ? " OK" : " TROP") << "\n";

        if (ok && (!trouvee || s > meilleure)) {
            trouvee = true;
            meilleure = s;
        }
    }

    if (trouvee) {
        std::cout << "MEILLEURE " << meilleure << "\n";
    } else {
        std::cout << "MEILLEURE AUCUNE\n";
    }
    return 0;
}
