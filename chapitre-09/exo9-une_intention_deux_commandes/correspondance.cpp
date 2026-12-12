#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

// Une action : une intention, declaree une seule fois. Aucun bouton ici.
struct Action {
    std::string nom;
    std::string usage;
};

// La table de correspondance : le seul endroit ou un usage devient une commande.
using Table = std::map<std::string, std::string>;

static Table lireTable() {
    Table table;
    long long u = 0;
    std::cin >> u;
    for (long long i = 0; i < u; ++i) {
        std::string usage, commande;
        std::cin >> usage >> commande;
        table[usage] = commande;
    }
    return table;
}

// Joue les images d'une table et rend les lignes d'images.
static std::vector<std::string> jouer(const std::vector<Action>& actions, const Table& table) {
    std::vector<std::string> lignes;
    std::vector<bool> appuyee(actions.size(), false);  // rien n'est appuye au depart

    long long t = 0;
    std::cin >> t;
    for (long long image = 1; image <= t; ++image) {
        long long k = 0;
        std::cin >> k;
        std::set<std::string> tenues;
        for (long long j = 0; j < k; ++j) {
            std::string commande;
            std::cin >> commande;
            tenues.insert(commande);
        }

        std::string ligne = std::to_string(image);
        bool aucune = true;
        for (std::size_t a = 0; a < actions.size(); ++a) {
            const auto it = table.find(actions[a].usage);
            const bool maintenant = (it != table.end()) && tenues.count(it->second) > 0;
            if (maintenant && !appuyee[a]) {
                ligne += " " + actions[a].nom;
                aucune = false;
            }
            appuyee[a] = maintenant;
        }
        if (aucune) {
            ligne += " -";
        }
        lignes.push_back(ligne);
    }
    return lignes;
}

int main() {
    long long a = 0;
    std::cin >> a;
    std::vector<Action> actions;
    for (long long i = 0; i < a; ++i) {
        Action action;
        std::cin >> action.nom >> action.usage;
        actions.push_back(action);
    }

    std::vector<std::vector<std::string>> resultats;
    for (int numero = 1; numero <= 2; ++numero) {
        const Table table = lireTable();
        std::cout << "TABLE " << numero << "\n";
        for (const Action& action : actions) {
            if (table.find(action.usage) == table.end()) {
                std::cout << "INACTIVE " << action.nom << "\n";
            }
        }
        const std::vector<std::string> lignes = jouer(actions, table);
        for (const std::string& ligne : lignes) {
            std::cout << ligne << "\n";
        }
        resultats.push_back(lignes);
    }

    std::cout << "IDENTIQUES " << (resultats[0] == resultats[1] ? "OUI" : "NON") << "\n";
    return 0;
}
