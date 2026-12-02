#include <iostream>
#include <string>

int main() {
    long long v = 0, dt = 0, t = 0;
    std::cin >> v >> dt >> t;

    // Vitesse en mm/s fois des ms : des micrometres.
    std::cout << "ATTENDUE " << (t * v * dt) << "\n";

    long long n = 0;
    std::cin >> n;
    long long fausses = 0;
    for (long long i = 1; i <= n; ++i) {
        long long e = 0, k = 1;
        std::string d;
        if (!(std::cin >> e >> d >> k)) {
            break;
        }
        if (k <= 0) {
            k = 1;
        }

        // Une mise a jour par image dehors, une par oeil dedans.
        const long long u = (d == "DEDANS") ? e : 1;
        // Division faite a la fin, tronquee vers zero comme en C++.
        const long long position = t * u * v * dt / k;

        std::string verdict;
        if (u == k) {
            verdict = "JUSTE";
        } else if (u > k) {
            verdict = "TROP_VITE";
            ++fausses;
        } else {
            verdict = "TROP_LENT";
            ++fausses;
        }
        std::cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
