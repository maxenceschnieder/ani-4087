#include <iostream>
#include <string>

// Racine carree entiere, arrondie vers le bas.
static long long racineEntiere(long long n) {
    if (n <= 0) {
        return 0;
    }
    long long r = 0;
    long long bas = 0, haut = 3037000499LL;  // racine de la plus grande valeur 64 bits
    while (bas <= haut) {
        const long long milieu = bas + (haut - bas) / 2;
        if (milieu <= n / milieu) {
            r = milieu;
            bas = milieu + 1;
        } else {
            haut = milieu - 1;
        }
    }
    return r;
}

static std::string cote(long long r) {
    if (r > 0) {
        return "DROITE";
    }
    if (r < 0) {
        return "GAUCHE";
    }
    return "AXE";
}

int main() {
    long long sx = 0, sz = 0, n = 0;
    std::cin >> sx >> sz >> n;

    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};

    long long decalageX = 0;
    long long decalageZ = 0;
    long long ecartMax = 0;

    for (long long t = 1; t <= n; ++t) {
        long long hx = 0, hz = 0, k = 0, mx = 0, mz = 0;
        std::cin >> hx >> hz >> k >> mx >> mz;

        // Le deplacement du manche s'ajoute au decalage avant tout autre calcul.
        decalageX += mx;
        decalageZ += mz;
        k = ((k % 4) + 4) % 4;

        // AVEC : la tete plus le decalage. SANS : la tete seule, l'oubli.
        const long long avecX = hx + decalageX;
        const long long avecZ = hz + decalageZ;
        const long long sansX = hx;
        const long long sansZ = hz;

        const long long vax = sx - avecX, vaz = sz - avecZ;
        const long long vsx = sx - sansX, vsz = sz - sansZ;
        const long long distAvec = racineEntiere(vax * vax + vaz * vaz);
        const long long distSans = racineEntiere(vsx * vsx + vsz * vsz);
        const long long rAvec = vax * droiteX[k] + vaz * droiteZ[k];
        const long long rSans = vsx * droiteX[k] + vsz * droiteZ[k];

        const long long ecart = distAvec > distSans ? distAvec - distSans : distSans - distAvec;
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }
        std::cout << t << " AVEC " << distAvec << " " << cote(rAvec) << " SANS " << distSans << " " << cote(rSans) << "\n";
    }

    std::cout << "ECART_MAX " << ecartMax << "\n";
    return 0;
}
