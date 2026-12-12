#include <iostream>
#include <string>

struct Pose {
    long long x = 0;
    long long y = 0;
    long long z = 0;
    long long k = 0;
};

// Tourne (x, z) de k quarts de tour ; y ne tourne pas.
static void tourner(long long x, long long z, long long k, long long& rx, long long& rz) {
    switch (((k % 4) + 4) % 4) {
        case 1: rx = z; rz = -x; break;
        case 2: rx = -x; rz = -z; break;
        case 3: rx = -z; rz = x; break;
        default: rx = x; rz = z; break;
    }
}

// Passage de LOCAL a STAGE : l'ancre composee avec la pose.
static Pose composer(const Pose& ancre, const Pose& p) {
    Pose r;
    long long rx = 0, rz = 0;
    tourner(p.x, p.z, ancre.k, rx, rz);
    r.x = ancre.x + rx;
    r.y = ancre.y + p.y;
    r.z = ancre.z + rz;
    r.k = (ancre.k + p.k) % 4;
    return r;
}

int main() {
    Pose ancre;
    std::cin >> ancre.x >> ancre.y >> ancre.z >> ancre.k;
    long long n = 0;
    std::cin >> n;

    long long justes = 0;
    long long fausses = 0;
    for (long long i = 1; i <= n; ++i) {
        std::string d, c;
        Pose p;
        std::cin >> d >> c >> p.x >> p.y >> p.z >> p.k;

        const Pose vraie = (d == "S") ? p : composer(ancre, p);
        const Pose crue = (c == "S") ? p : composer(ancre, p);

        const long long dx = crue.x - vraie.x;
        const long long dy = crue.y - vraie.y;
        const long long dz = crue.z - vraie.z;
        const long long dk = (crue.k - vraie.k + 4) % 4;

        std::cout << i << " CRU " << crue.x << " " << crue.y << " " << crue.z << " " << crue.k << "\n";
        std::cout << i << " ECART " << dx << " " << dy << " " << dz << " " << dk << "\n";
        if (dx == 0 && dy == 0 && dz == 0 && dk == 0) {
            ++justes;
        } else {
            ++fausses;
        }
    }

    std::cout << "JUSTES " << justes << "\n";
    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
