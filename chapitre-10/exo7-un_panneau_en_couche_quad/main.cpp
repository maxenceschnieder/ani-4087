#include <cmath>
#include <iostream>
#include <string>

static void tourner(long long x, long long z, long long k, long long& rx, long long& rz) {
    switch (((k % 4) + 4) % 4) {
        case 1: rx = z; rz = -x; break;
        case 2: rx = -x; rz = -z; break;
        case 3: rx = -z; rz = x; break;
        default: rx = x; rz = z; break;
    }
}

int main() {
    long long ax = 0, ay = 0, az = 0, ak = 0;
    long long ex = 0, ey = 0, ez = 0;
    long long n = 0;
    std::cin >> ax >> ay >> az >> ak >> ex >> ey >> ez >> n;

    for (long long i = 1; i <= n; ++i) {
        std::string espace;
        long long x = 0, y = 0, z = 0, k = 0, w = 0, h = 0;
        std::cin >> espace >> x >> y >> z >> k >> w >> h;

        // Dans ce module, une couche quad sans espace precise est dans LOCAL.
        const bool stage = (espace == "S");
        long long cx = x, cy = y, cz = z, ck = k % 4;
        if (!stage) {
            long long rx = 0, rz = 0;
            tourner(x, z, ak, rx, rz);
            cx = ax + rx;
            cy = ay + y;
            cz = az + rz;
            ck = (ak + k) % 4;
        }

        std::cout << "PANNEAU " << i << " " << (stage ? "STAGE" : "LOCAL") << "\n";
        const long long coinsX[4] = {-w / 2, w / 2, w / 2, -w / 2};
        const long long coinsY[4] = {-h / 2, -h / 2, h / 2, h / 2};
        for (int c = 0; c < 4; ++c) {
            long long rx = 0, rz = 0;
            tourner(coinsX[c], 0, ck, rx, rz);
            // La hauteur d'un coin ne tourne jamais avec le lacet.
            std::cout << (cx + rx) << " " << (cy + coinsY[c]) << " " << (cz + rz) << "\n";
        }

        const double dx = static_cast<double>(cx - ex);
        const double dy = static_cast<double>(cy - ey);
        const double dz = static_cast<double>(cz - ez);
        std::cout << "DISTANCE " << std::llround(std::sqrt(dx * dx + dy * dy + dz * dz)) << "\n";
    }

    std::cout << "PANNEAUX " << (n > 0 ? n : 0) << "\n";
    return 0;
}
