#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Poste {
    std::string nom;
    long long valeur;
};

int main() {
    long long tout = 0, n = 0;
    std::cin >> tout >> n;

    std::vector<Poste> postes;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long t = 0;
        if (!(std::cin >> nom >> t)) {
            break;
        }
        // Cout d'un poste : ce que l'on gagne en le coupant seul.
        postes.push_back(Poste{nom, tout - t});
    }

    // Du plus cher au moins cher ; a cout egal, l'ordre de l'entree.
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste& p, const Poste& q) { return p.valeur > q.valeur; });

    long long total = 0;
    for (std::size_t r = 0; r < postes.size(); ++r) {
        total += postes[r].valeur;
        std::cout << (r + 1) << " " << postes[r].nom << " " << postes[r].valeur << "\n";
    }
    std::cout << "TOTAL " << total << "\n";
    std::cout << "RESTE " << (tout - total) << "\n";
    return 0;
}
