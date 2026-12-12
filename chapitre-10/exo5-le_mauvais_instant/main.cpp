#include <iostream>
#include <string>

static long long valeurAbsolue(long long x) {
    return x < 0 ? -x : x;
}

int main() {
    long long w = 0, t = 0;
    std::cin >> w >> t;

    long long fausses = 0;
    long long pireCasque = 0;
    long long pireSimulateur = 0;
    for (long long i = 1; i <= t; ++i) {
        long long p = 0, s = 0, a = 0;
        std::string m;
        std::cin >> p >> s >> a >> m;

        // Tout en 64 bits : w x P depasse un int quand les instants sont grands.
        const long long rendu = w * p;
        const long long soumise = (m == "R") ? w * p : w * s;
        const long long casque = soumise - rendu;
        const long long simulateur = w * a - w * p;

        if (casque != 0) {
            ++fausses;
        }
        if (valeurAbsolue(casque) > pireCasque) {
            pireCasque = valeurAbsolue(casque);
        }
        if (valeurAbsolue(simulateur) > pireSimulateur) {
            pireSimulateur = valeurAbsolue(simulateur);
        }
        std::cout << i << " CASQUE " << casque << " SIMULATEUR " << simulateur << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";
    std::cout << "PIRE CASQUE " << pireCasque << "\n";
    std::cout << "PIRE SIMULATEUR " << pireSimulateur << "\n";
    return 0;
}
