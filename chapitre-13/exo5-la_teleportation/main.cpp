#include <iostream>

int main() {
    long long l = 0, px = 0, pz = 0, n = 0;
    std::cin >> l >> px >> pz >> n;

    bool tenue = false;      // la gachette etait tenue a l'image precedente
    bool viseValide = false;  // ce que l'on visait a la derniere image tenue
    long long viseX = 0;
    long long viseZ = 0;
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i) {
        long long g = 0, ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            viseValide = false;
            if (dy < 0) {
                // Division faite a la fin, tronquee vers zero.
                const long long x = ox + dx * oy / (-dy);
                const long long z = oz + dz * oy / (-dy);
                if (x >= -l && x <= l && z >= -l && z <= l) {
                    viseValide = true;
                    viseX = x;
                    viseZ = z;
                }
            }
            if (viseValide) {
                std::cout << i << " VISE " << viseX << " " << viseZ << "\n";
            } else {
                std::cout << i << " VISE HORS\n";
            }
            tenue = true;
        } else {
            if (tenue) {
                if (viseValide) {
                    px = viseX;
                    pz = viseZ;
                    ++sauts;
                    std::cout << i << " SAUT " << px << " " << pz << "\n";
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
        }
    }

    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}
