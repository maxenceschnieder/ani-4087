#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double pi = 3.14159265358979323846;

    long long l = 0, c = 1, n = 0;
    std::cin >> l >> c >> n;

    // Densite du casque, en pixels par degre : surtout pas de division entiere.
    const double densite = static_cast<double>(l) / static_cast<double>(c);
    // L'angle qui couvre exactement 20 pixels, en degres.
    const double angleMin = 20.0 / densite;

    long long lisibles = 0;
    for (long long i = 0; i < n; ++i) {
        long long h = 0, d = 1;
        std::cin >> h >> d;

        // atan rend des radians : on convertit en degres avant la densite.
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

        // tan attend des radians.
        const double hauteurMin = 2.0 * d * std::tan(angleMin / 2.0 * pi / 180.0);
        const long long m = static_cast<long long>(std::ceil(hauteurMin));

        std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict, m);
    }

    std::printf("LISIBLES %lld SUR %lld\n", lisibles, n > 0 ? n : 0);
    return 0;
}
