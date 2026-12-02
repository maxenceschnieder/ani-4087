#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Trie une colonne seule et rend sa mediane (place (N - 1) / 2).
static long long mediane(std::vector<long long> colonne) {
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

static long long maximum(const std::vector<long long>& colonne) {
    return *std::max_element(colonne.begin(), colonne.end());
}

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    const int nbCompteurs = 5;
    const std::string noms[nbCompteurs] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    std::vector<std::vector<long long>> colonnes(nbCompteurs);
    for (long long i = 0; i < n; ++i) {
        for (int k = 0; k < nbCompteurs; ++k) {
            long long v = 0;
            std::cin >> v;
            colonnes[k].push_back(v);
        }
    }

    long long medianes[nbCompteurs];
    for (int k = 0; k < nbCompteurs; ++k) {
        medianes[k] = mediane(colonnes[k]);
        std::cout << noms[k] << " MEDIANE " << medianes[k] << " MAX " << maximum(colonnes[k]) << "\n";
    }

    if (medianes[0] > medianes[1]) {
        std::cout << "LIMITE CARTE\n";
    } else if (medianes[1] > medianes[0]) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }
    return 0;
}
