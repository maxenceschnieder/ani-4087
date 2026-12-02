#include <algorithm>
#include <iostream>
#include <vector>

// Plus grand multiple de l inferieur ou egal a v (v peut etre negatif).
static long long multipleInferieur(long long v, long long l) {
    long long q = v / l;
    if (v % l != 0 && v < 0) {
        --q;
    }
    return q * l;
}

int main() {
    long long b = 0, l = 1, n = 0;
    std::cin >> b >> l >> n;
    if (l <= 0) {
        l = 1;
    }

    std::vector<long long> temps;
    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        if (!(std::cin >> t)) {
            break;
        }
        temps.push_back(t);
    }
    if (temps.empty()) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    const long long nb = static_cast<long long>(temps.size());

    long long somme = 0;
    for (long long t : temps) {
        somme += t;
    }
    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());
    const long long minimum = tries.front();
    const long long maximum = tries.back();

    long long horsBudget = 0;
    for (long long t : temps) {
        if (t > b) {
            ++horsBudget;
        }
    }

    std::cout << "MOYENNE " << (somme / nb) << "\n";
    std::cout << "MEDIANE " << tries[static_cast<std::size_t>((nb - 1) / 2)] << "\n";
    std::cout << "MAX " << maximum << "\n";
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << (horsBudget * 1000 / nb) << "\n";

    // Histogramme : classes [a, a + L), vides comprises, jusqu'au maximum.
    for (long long a = multipleInferieur(minimum, l); a <= maximum; a += l) {
        long long compte = 0;
        for (long long t : temps) {
            if (t >= a && t < a + l) {
                ++compte;
            }
        }
        std::cout << "HISTO " << a << " " << compte << "\n";
    }

    // Plus longue suite d'images hors budget ; la premiere a longueur egale.
    long long meilleure = 0;
    long long debutMeilleure = 0;
    long long courante = 0;
    long long debutCourante = 0;
    for (long long i = 0; i < nb; ++i) {
        if (temps[static_cast<std::size_t>(i)] > b) {
            if (courante == 0) {
                debutCourante = i + 1;
            }
            ++courante;
            if (courante > meilleure) {
                meilleure = courante;
                debutMeilleure = debutCourante;
            }
        } else {
            courante = 0;
        }
    }
    if (meilleure == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << meilleure << " DEBUT " << debutMeilleure << "\n";
    }
    return 0;
}
