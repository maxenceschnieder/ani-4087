#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Personne {
    std::string nom;
    std::vector<std::string> classement;  // de la mieux notee a la moins bien notee
};

int main() {
    long long p = 0, c = 0;
    std::cin >> p >> c;

    std::vector<std::string> configs;
    for (long long j = 0; j < c; ++j) {
        std::string nom;
        std::cin >> nom;
        configs.push_back(nom);
    }

    if (p <= 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::map<std::string, long long> sommes;
    std::vector<long long> sommesPassage(static_cast<std::size_t>(c), 0);
    std::vector<Personne> personnes;

    for (long long i = 0; i < p; ++i) {
        Personne personne;
        std::cin >> personne.nom;
        std::map<std::string, long long> notes;
        for (long long k = 0; k < c; ++k) {
            std::string config;
            long long note = 0;
            std::cin >> config >> note;
            notes[config] = note;
            sommes[config] += note;
            sommesPassage[static_cast<std::size_t>(k)] += note;
        }

        // A note egale, l'ordre de la ligne des noms : tri stable sur cet ordre.
        personne.classement = configs;
        std::stable_sort(personne.classement.begin(), personne.classement.end(),
                         [&notes](const std::string& a, const std::string& b) {
                             return notes[a] > notes[b];
                         });
        personnes.push_back(personne);
    }

    bool identiques = true;
    for (const Personne& personne : personnes) {
        std::cout << personne.nom;
        for (const std::string& config : personne.classement) {
            std::cout << " " << config;
        }
        std::cout << "\n";
        if (personne.classement != personnes[0].classement) {
            identiques = false;
        }
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    for (const std::string& config : configs) {
        std::cout << "MOYENNE " << config << " " << (sommes[config] * 10 / p) << "\n";
    }
    for (long long k = 0; k < c; ++k) {
        std::cout << "PASSAGE " << (k + 1) << " " << (sommesPassage[static_cast<std::size_t>(k)] * 10 / p) << "\n";
    }

    // Une configuration au meme rang chez tout le monde, ou aucune.
    for (std::size_t rang = 0; rang < 2; ++rang) {
        std::string commune;
        if (rang < static_cast<std::size_t>(c)) {
            commune = personnes[0].classement[rang];
            for (const Personne& personne : personnes) {
                if (personne.classement[rang] != commune) {
                    commune.clear();
                    break;
                }
            }
        }
        std::cout << (rang == 0 ? "PREMIER_PARTOUT " : "SECOND_PARTOUT ")
                  << (commune.empty() ? "AUCUNE" : commune) << "\n";
    }
    return 0;
}
