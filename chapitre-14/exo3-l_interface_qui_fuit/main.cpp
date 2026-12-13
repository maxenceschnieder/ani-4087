#include <iostream>

// Le pas tire d'un ecart : la moitie, tronquee vers zero, et jamais nul si l'ecart ne l'est pas.
static long long pas(long long ecart) {
    long long p = ecart / 2;  // la division entiere du C++ tronque vers zero
    if (p == 0 && ecart != 0) {
        p = (ecart > 0) ? 1 : -1;
    }
    return p;
}

static long long valeurAbsolue(long long x) {
    return x < 0 ? -x : x;
}

int main() {
    long long a = 0, t = 0, k = 0;
    std::cin >> a >> t >> k;

    // Simulation M : compteur ancre au monde. Simulation T : ancre a la tete.
    long long lacetM = 0, lacetT = 0;
    long long ecartM = a, ecartT = a;
    long long luM = -1, luT = -1;

    for (long long essai = 0; essai <= k; ++essai) {
        if (essai > 0) {
            lacetM += pas(ecartM);
            ecartM = a - lacetM;
            lacetT += pas(ecartT);
            ecartT = a;  // ancre a la tete, l'ecart ne depend pas du lacet
        }
        if (luM < 0 && valeurAbsolue(ecartM) <= t) {
            luM = essai;
        }
        if (luT < 0 && valeurAbsolue(ecartT) <= t) {
            luT = essai;
        }
        std::cout << essai << " " << lacetM << " " << ecartM << " " << lacetT << " " << ecartT << "\n";
    }

    if (luM >= 0) {
        std::cout << "MONDE LU " << luM << "\n";
    } else {
        std::cout << "MONDE JAMAIS\n";
    }
    if (luT >= 0) {
        std::cout << "TETE LU " << luT << "\n";
    } else {
        std::cout << "TETE JAMAIS\n";
    }
    return 0;
}
