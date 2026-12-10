#include <cmath>
#include <iostream>

int main() {
    const double pi = 3.14159265358979323846;

    long long v = 0, dz = 0, n = 0;
    std::cin >> v >> dz >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    // Le decalage reste en double : on n'arrondit qu'a l'affichage.
    double ox = 0.0;
    double oz = 0.0;
    double distance = 0.0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0, tangage = 0, sx = 0, sy = 0, dt = 0;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const char* etat = "MARCHE";
        // Zone morte : on compare les carres, en entiers.
        if (sx * sx + sy * sy < dz * dz) {
            etat = "ZONE_MORTE";
        } else {
            const double l = lacet * pi / 180.0;
            const double t = tangage * pi / 180.0;
            // Avant aplati : la composante verticale est laissee de cote.
            double fx = -std::sin(l) * std::cos(t);
            double fz = -std::cos(l) * std::cos(t);
            const double longueur = std::sqrt(fx * fx + fz * fz);
            if (longueur <= 0.0001) {
                etat = "VERTICAL";
            } else {
                fx /= longueur;
                fz /= longueur;
                // Droite calculee dans le plan du sol.
                const double rx = -fz;
                const double rz = fx;

                const double a = std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                const double m = dz / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double d = v * u * dt / 1000.0;

                const double nx = sx / (1000.0 * a);
                const double ny = sy / (1000.0 * a);
                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;
                ox += px;
                oz += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }
        std::cout << i << " " << std::llround(ox) << " " << std::llround(oz) << " " << etat << "\n";
    }
    std::cout << "DISTANCE " << std::llround(distance) << "\n";
    return 0;
}
