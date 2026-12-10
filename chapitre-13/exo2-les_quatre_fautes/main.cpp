#include <cmath>
#include <iostream>
#include <string>

int main() {
    const double pi = 3.14159265358979323846;

    long long v = 0, n = 0;
    std::cin >> v >> n;
    if (n <= 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    long long plonge = 0, monte = 0, lent = 0, roule = 0, garde = 0;
    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0, tangage = 0, roulis = 0;
        std::cin >> lacet >> tangage >> roulis;

        const double l = lacet * pi / 180.0;
        const double t = tangage * pi / 180.0;
        const double r = roulis * pi / 180.0;

        const double fx = -std::cos(t) * std::sin(l);
        const double fy = std::sin(t);
        const double fz = -std::cos(t) * std::cos(l);
        const double ry = std::sin(r) * std::cos(t);
        const double horizontal = std::sqrt(fx * fx + fz * fz);

        // Le garde-fou se teste avant tout arrondi.
        const bool estGarde = horizontal <= 0.0001;

        const long long vy = std::llround(v * fy);
        const long long h = std::llround(v * horizontal);
        const long long ly = std::llround(v * ry);

        std::string symptomes;
        if (vy < 0) {
            symptomes += " PLONGE";
            ++plonge;
        }
        if (vy > 0) {
            symptomes += " MONTE";
            ++monte;
        }
        if (h < v) {
            symptomes += " LENT";
            ++lent;
        }
        if (ly != 0) {
            symptomes += " ROULE";
            ++roule;
        }
        if (estGarde) {
            symptomes += " GARDE";
            ++garde;
        }
        if (symptomes.empty()) {
            symptomes = " AUCUNE";
        }
        std::cout << i << " " << vy << " " << h << " " << ly << symptomes << "\n";
    }
    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent
              << " ROULE " << roule << " GARDE " << garde << "\n";
    return 0;
}
