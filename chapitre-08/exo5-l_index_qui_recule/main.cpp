#include <cstdint>
#include <iostream>

int main() {
    long long lignes = 0;
    std::cin >> lignes;

    long long refusees = 0;
    long long fauxSigne = 0;
    long long fauxNonSigne = 0;

    for (long long i = 0; i < lignes; ++i) {
        unsigned long long n = 0, r = 0;  // r peut depasser un milliard : 64 bits
        std::cin >> n >> r;
        if (n == 0 || n > 4) {
            std::cout << n << " " << r << " REFUSEE\n";
            ++refusees;
            continue;
        }

        const unsigned long long prochaine = r % n;
        const unsigned long long juste = (prochaine + n - 1) % n;  // l'ecriture du moteur

        // Ecriture courte en int : le reste d'un negatif est negatif.
        const int signe = (static_cast<int>(prochaine) - 1) % static_cast<int>(n);
        // Ecriture courte en uint32_t : 0 - 1 vaut 4294967295.
        const std::uint32_t nonSigne =
            (static_cast<std::uint32_t>(prochaine) - 1u) % static_cast<std::uint32_t>(n);

        if (static_cast<long long>(signe) != static_cast<long long>(juste)) {
            ++fauxSigne;
        }
        if (static_cast<unsigned long long>(nonSigne) != juste) {
            ++fauxNonSigne;
        }
        std::cout << n << " " << r << " " << prochaine << " " << juste << " " << signe << " " << nonSigne << "\n";
    }

    std::cout << "REFUSEES " << refusees << "\n";
    std::cout << "FAUX SIGNE " << fauxSigne << "\n";
    std::cout << "FAUX NON SIGNE " << fauxNonSigne << "\n";
    return 0;
}
