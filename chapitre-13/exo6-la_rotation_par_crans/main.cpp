#include <iostream>

int main() {
    long long s = 0, c = 0, n = 0;
    std::cin >> s >> c >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    long long crans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        std::cin >> a;
        const long long absolu = a < 0 ? -a : a;

        if (absolu > s) {
            ++sansArmement;
        }

        long long pivot = 0;
        if (!arme && absolu > s) {
            pivot = (a > 0) ? c : -c;
            arme = true;
        } else if (arme && 2 * absolu < s) {
            // Il faut relacher sous la moitie du seuil pour recommencer.
            arme = false;
        }

        if (pivot != 0) {
            ++crans;
        }
        cumul += pivot;
        const long long lacet = ((cumul % 360) + 360) % 360;
        std::cout << i << " " << pivot << " " << lacet << "\n";
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << "\n";
    return 0;
}
