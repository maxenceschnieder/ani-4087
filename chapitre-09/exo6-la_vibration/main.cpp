#include <iostream>
#include <string>

int main() {
    long long n = 0;
    std::cin >> n;

    long long bonnes = 0;
    long long longues = 0;
    long long muettes = 0;
    long long temps = 0;  // 64 bits : le total peut depasser un int

    for (long long i = 1; i <= n; ++i) {
        // L'ordre du code : amplitude, duree, frequence.
        long long a = 0, d = 0, f = 0;
        std::cin >> a >> d >> f;

        long long amplitude = a;
        if (amplitude < 0) {
            amplitude = 0;
        }
        if (amplitude > 100) {
            amplitude = 100;
        }
        const std::string duree = (d > 0) ? std::to_string(d) : "MIN";
        const std::string frequence = (f > 0) ? std::to_string(f) : "DEFAUT";

        std::string verdict;
        if (amplitude == 0) {
            verdict = "MUETTE";
            ++muettes;
        } else if (d < 50) {
            verdict = "BREVE";
        } else if (d <= 200) {
            verdict = "BONNE";
            ++bonnes;
        } else {
            verdict = "LONGUE";
            ++longues;
        }
        if (d > 0) {
            temps += d;
        }
        std::cout << i << " " << amplitude << " " << duree << " " << frequence << " " << verdict << "\n";
    }

    std::cout << "BONNES " << bonnes << "\n";
    std::cout << "LONGUES " << longues << "\n";
    std::cout << "MUETTES " << muettes << "\n";
    std::cout << "TEMPS " << temps << "\n";
    return 0;
}
