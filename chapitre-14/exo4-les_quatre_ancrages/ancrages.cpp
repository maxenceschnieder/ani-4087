#include <iostream>
#include <string>

static long long reduire(long long k) {
    return ((k % 4) + 4) % 4;
}

// Un decalage local (a, b) tourne de k quarts de tour.
static void tourner(long long a, long long b, long long k, long long& x, long long& z) {
    switch (reduire(k)) {
        case 1: x = b; z = -a; break;
        case 2: x = -a; z = -b; break;
        case 3: x = -b; z = a; break;
        default: x = a; z = b; break;
    }
}

int main() {
    long long mx = 0, mz = 0, bx = 0, bz = 0, tx = 0, tz = 0, ax = 0, az = 0;
    std::cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az;
    long long n = 0;
    std::cin >> n;

    const long long avantX[4] = {0, -1, 0, 1};
    const long long avantZ[4] = {-1, 0, 1, 0};
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};
    const std::string noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    long long vus[4] = {0, 0, 0, 0};

    for (long long t = 1; t <= n; ++t) {
        long long hx = 0, hz = 0, hk = 0, px = 0, pz = 0, pk = 0;
        std::cin >> hx >> hz >> hk >> px >> pz >> pk;
        hk = reduire(hk);
        pk = reduire(pk);

        long long x[4], z[4];
        // Au monde : immobile.
        x[0] = mx;
        z[0] = mz;
        // Au corps : la position de la tete, jamais son lacet.
        x[1] = hx + bx;
        z[1] = hz + bz;
        // A la main : le decalage tourne avec la main.
        long long rx = 0, rz = 0;
        tourner(ax, az, pk, rx, rz);
        x[2] = px + rx;
        z[2] = pz + rz;
        // A la tete : le decalage tourne avec la tete.
        tourner(tx, tz, hk, rx, rz);
        x[3] = hx + rx;
        z[3] = hz + rz;

        for (int a = 0; a < 4; ++a) {
            const long long vx = x[a] - hx;
            const long long vz = z[a] - hz;
            const long long f = vx * avantX[hk] + vz * avantZ[hk];
            const long long g = vx * droiteX[hk] + vz * droiteZ[hk];
            const long long absG = g < 0 ? -g : g;
            const bool vu = f > 0 && absG <= f;
            if (vu) {
                ++vus[a];
            }
            std::cout << t << " " << noms[a] << " " << x[a] << " " << z[a] << " " << (vu ? "VU" : "HORS") << "\n";
        }
    }

    std::cout << "VU MONDE " << vus[0] << " CORPS " << vus[1] << " MAIN " << vus[2] << " TETE " << vus[3] << "\n";
    return 0;
}
