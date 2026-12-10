#include <iostream>

struct Bilan {
    long long distance = 0;
    long long saut = 0;
    long long image = 0;
};

static long long valeurAbsolue(long long x) {
    return x < 0 ? -x : x;
}

static void ajouter(Bilan& bilan, long long deplacement, long long i) {
    bilan.distance += deplacement;
    const long long absolu = valeurAbsolue(deplacement);
    if (absolu > bilan.saut) {
        bilan.saut = absolu;
        bilan.image = i;
    }
}

static void afficher(const char* nom, const Bilan& bilan) {
    std::cout << nom << " DISTANCE " << bilan.distance << " SAUT " << bilan.saut << " IMAGE ";
    if (bilan.saut == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << bilan.image << "\n";
    }
}

int main() {
    long long v = 0, b = 0, d = 0;
    long long t0 = 0, n = 0;
    std::cin >> v >> b >> d >> t0 >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    Bilan sans;
    Bilan avec;
    long long remplaces = 0;
    long long precedent = t0;
    for (long long i = 1; i <= n; ++i) {
        long long t = 0, p = 0;
        std::cin >> t >> p;
        const long long pas = t - precedent;
        precedent = t;

        long long pasBorne = pas;
        if (pas < 0 || pas > b) {
            pasBorne = d;
            ++remplaces;
        }

        // mm/s fois ms : des micrometres, sur 64 bits.
        ajouter(sans, v * pas * p, i);
        ajouter(avec, v * pasBorne * p, i);
    }

    afficher("SANS_BORNE", sans);
    afficher("AVEC_BORNE", avec);
    std::cout << "REMPLACES " << remplaces << "\n";
    return 0;
}
