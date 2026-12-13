#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double pi = 3.14159265358979323846;

    long long l = 0, c = 1;
    long long px = 0, pz = 0, nx = 0, nz = 0, h = 0;
    long long p = 0;
    std::cin >> l >> c >> px >> pz >> nx >> nz >> h >> p;

    const double densite = static_cast<double>(l) / static_cast<double>(c);

    long long lisibles = 0;
    bool retenue = false;      // au moins une position ni DOS ni TROP_PRES
    double distanceMax = 0.0;  // la plus grande distance retenue, lisible ou non

    for (long long i = 1; i <= p; ++i) {
        long long x = 0, z = 0;
        std::cin >> x >> z;
        const long long vx = x - px;
        const long long vz = z - pz;

        // Le dos du panneau : produit scalaire avec sa direction, nul compris.
        if (vx * nx + vz * nz <= 0) {
            std::printf("%lld DOS\n", i);
            continue;
        }

        // La limite de 500 mm se compare sur les carres, en entiers.
        const long long carre = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(carre));
        if (carre < 250000) {
            std::printf("%lld %lld TROP_PRES\n", i, std::llround(d));
            continue;
        }

        const double angle = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * 180.0 / pi;
        const double pixels = angle * densite;
        const char* verdict = "LISIBLE";
        if (pixels < 12.0) {
            verdict = "ILLISIBLE";
        } else if (pixels < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }
        std::printf("%lld %lld %.1f %s\n", i, std::llround(d), pixels, verdict);

        if (!retenue || d > distanceMax) {
            distanceMax = d;
            retenue = true;
        }
    }

    std::printf("LISIBLE %lld SUR %lld\n", lisibles, p > 0 ? p : 0);
    if (retenue) {
        const double angleMin = 20.0 / densite;
        const double m = 2.0 * distanceMax * std::tan(angleMin / 2.0 * pi / 180.0);
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(m)));
    } else {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    }
    return 0;
}
