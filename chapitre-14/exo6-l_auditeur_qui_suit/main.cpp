#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    const double pi = 3.14159265358979323846;

    long long hx = 0, hy = 0, hz = 0, sx = 0, sy = 0, sz = 0;
    std::string mode;
    long long n = 0;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> n;

    std::vector<long long> lacets;
    for (long long i = 0; i < n; ++i) {
        long long l = 0;
        std::cin >> l;
        lacets.push_back(l);
    }

    // Les positions sont en centimetres, la distance en metres.
    const double vx = (sx - hx) / 100.0;
    const double vy = (sy - hy) / 100.0;
    const double vz = (sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool memePlace = (sx == hx && sy == hy && sz == hz);
    // Plancher d'un metre : une source collee a l'oreille ne fait pas mal.
    const double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    std::set<std::pair<long long, long long>> couples;
    for (std::size_t i = 0; i < lacets.size(); ++i) {
        // FIGEE : l'auditeur garde le premier lacet, c'est l'oubli de l'orientation.
        const long long lacetAuditeur = (mode == "FIGEE") ? lacets[0] : lacets[i];
        const double l = lacetAuditeur * pi / 180.0;

        double g = 1.0;
        double d = 1.0;
        if (!memePlace) {
            const double c = (vx * std::cos(l) - vz * std::sin(l)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        }

        // On compte sur les valeurs arrondies, celles qui sont affichees.
        const long long gm = std::llround(g * 1000.0);
        const long long dm = std::llround(d * 1000.0);
        couples.insert(std::make_pair(gm, dm));
        std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lacets[i], gm / 1000, gm % 1000, dm / 1000, dm % 1000, cote);
    }

    std::printf("DIFFERENTES %lld\n", static_cast<long long>(couples.size()));
    return 0;
}
