#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 1, t = 0, x0 = 0, v = 0;
    std::cin >> n >> t >> x0 >> v;
    if (n <= 0) {
        n = 1;
    }
    std::string modes;
    if (t > 0) {
        std::cin >> modes;
    }

    // Chaque emplacement garde le numero de la derniere trame peinte dedans.
    std::vector<long long> emplacements(static_cast<std::size_t>(n), 0);
    long long prochaine = 0;

    bool precedenteMontree = false;
    long long positionPrecedente = 0;
    bool aucunSaut = true;
    long long sautMin = 0;
    long long sautMax = 0;

    for (long long trame = 1; trame <= t; ++trame) {
        const char mode = (static_cast<std::size_t>(trame - 1) < modes.size())
                              ? modes[static_cast<std::size_t>(trame - 1)]
                              : 'D';

        const long long empruntee = prochaine;
        emplacements[static_cast<std::size_t>(empruntee)] = trame;

        long long soumis = empruntee;  // mode A : l'index emprunte
        if (mode == 'P') {
            // Lu AVANT la liberation : l'image de la trame d'avant.
            soumis = (prochaine + n - 1) % n;
        }
        prochaine = (prochaine + 1) % n;  // ReleaseImage
        if (mode == 'D') {
            // Lu APRES la liberation : l'image que l'on vient de peindre.
            soumis = (prochaine + n - 1) % n;
        }

        const long long f = emplacements[static_cast<std::size_t>(soumis)];
        if (f == 0) {
            std::cout << trame << " NOIR -\n";
            precedenteMontree = false;
            continue;
        }

        const long long position = x0 + v * f;
        std::cout << trame << " " << position << " ";
        if (trame == 1 || !precedenteMontree) {
            std::cout << "-\n";
        } else {
            const long long saut = position - positionPrecedente;
            std::cout << saut << "\n";
            if (aucunSaut || saut < sautMin) {
                sautMin = saut;
            }
            if (aucunSaut || saut > sautMax) {
                sautMax = saut;
            }
            aucunSaut = false;
        }
        precedenteMontree = true;
        positionPrecedente = position;
    }

    if (aucunSaut) {
        std::cout << "SAUTS AUCUN\n";
    } else {
        std::cout << "SAUT MIN " << sautMin << "\n";
        std::cout << "SAUT MAX " << sautMax << "\n";
        std::cout << "TREMBLE " << (sautMin != sautMax ? "OUI" : "NON") << "\n";
    }
    return 0;
}
