#include <cmath>
#include <iostream>

int main() {
    long long cx = 0, cy = 0, zp = 0, w = 1, h = 1;
    long long largeurPixels = 1, hauteurPixels = 1;
    long long r = 0;
    std::cin >> cx >> cy >> zp >> w >> h >> largeurPixels >> hauteurPixels >> r;

    long long touches = 0;
    for (long long i = 1; i <= r; ++i) {
        long long ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // Les trois refus, dans l'ordre, avant tout calcul.
        if (oz <= zp) {
            std::cout << i << " DOS\n";
            continue;
        }
        if (dz == 0) {
            std::cout << i << " PARALLELE\n";
            continue;
        }
        if (dz > 0) {
            std::cout << i << " OPPOSE\n";
            continue;
        }

        // Le point touche, en nombres a virgule.
        const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        const double x = ox + t * dx;
        const double y = oy + t * dy;

        // u de gauche a droite ; v de haut en bas, car les lignes de pixels partent du haut.
        const double u = (x - (cx - w / 2.0)) / w;
        const double v = ((cy + h / 2.0) - y) / h;
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::cout << i << " HORS\n";
            continue;
        }

        const long long colonne = static_cast<long long>(std::floor(u * largeurPixels));
        const long long ligne = static_cast<long long>(std::floor(v * hauteurPixels));
        std::cout << i << " PIXEL " << colonne << " " << ligne << "\n";
        ++touches;
    }

    std::cout << "TOUCHES " << touches << " SUR " << (r > 0 ? r : 0) << "\n";
    return 0;
}
