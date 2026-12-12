#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Liaison {
    std::string main;
    std::string commande;
};

struct Action {
    std::string nom;
    Liaison liaison;
};

// Lit un manche a partir de quatre commandes : droite, gauche, haut, bas.
static std::string manche(const std::set<std::string>& tenues, const char* droite,
                          const char* gauche, const char* haut, const char* bas) {
    int x = 0;
    int y = 0;
    if (tenues.count(droite)) {
        x += 1;
    }
    if (tenues.count(gauche)) {
        x -= 1;
    }
    if (tenues.count(haut)) {
        y += 1;
    }
    if (tenues.count(bas)) {
        y -= 1;
    }
    return std::to_string(x) + "," + std::to_string(y);
}

int main() {
    // La table du simulateur, usage par usage.
    const std::map<std::string, Liaison> table = {
        {"SELECT", {"DROITE", "SOURIS_G"}},
        {"GRAB", {"DROITE", "SOURIS_D"}},
        {"MENU", {"GAUCHE", "TAB"}},
        {"MOVE", {"GAUCHE", "FLECHES"}},
        {"AIM_POSE", {"DROITE", "AUCUNE"}},
        {"GRIP_POSE", {"DROITE", "AUCUNE"}},
        {"HAPTIC", {"DROITE", "AUCUNE"}},
        {"SELECT_LEFT", {"GAUCHE", "SOURIS_M"}},
        {"GRAB_LEFT", {"GAUCHE", "MAJ_G"}},
        {"AIM_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"GRIP_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"HAPTIC_LEFT", {"GAUCHE", "AUCUNE"}},
        {"MOVE_RIGHT", {"DROITE", "IJKL"}},
    };
    const std::set<std::string> touchesTete = {"Z", "Q", "S", "D", "W", "A"};

    long long a = 0, t = 0;
    std::cin >> a >> t;

    std::vector<Action> actions;
    long long droite = 0;
    long long gauche = 0;
    for (long long i = 0; i < a; ++i) {
        std::string nom, usage;
        std::cin >> nom >> usage;
        const auto it = table.find(usage);
        const Liaison liaison = (it == table.end()) ? Liaison{"DROITE", "AUCUNE"} : it->second;
        actions.push_back(Action{nom, liaison});
        if (liaison.main == "DROITE") {
            ++droite;
        } else {
            ++gauche;
        }
        std::cout << nom << " " << liaison.main << " " << liaison.commande << "\n";
    }

    long long tete = 0;
    for (long long image = 1; image <= t; ++image) {
        long long k = 0;
        std::cin >> k;
        std::set<std::string> tenues;
        bool teteBouge = false;
        for (long long j = 0; j < k; ++j) {
            std::string commande;
            std::cin >> commande;
            tenues.insert(commande);
            if (touchesTete.count(commande)) {
                teteBouge = true;
            }
        }
        if (teteBouge) {
            ++tete;
        }

        std::cout << image;
        for (const Action& action : actions) {
            const std::string& commande = action.liaison.commande;
            std::string valeur;
            if (commande == "AUCUNE") {
                valeur = "-";
            } else if (commande == "FLECHES") {
                valeur = manche(tenues, "F_DROITE", "F_GAUCHE", "F_HAUT", "F_BAS");
            } else if (commande == "IJKL") {
                valeur = manche(tenues, "L", "J", "I", "K");
            } else {
                valeur = tenues.count(commande) ? "1" : "0";
            }
            std::cout << " " << valeur;
        }
        std::cout << "\n";
    }

    std::cout << "DROITE " << droite << "\n";
    std::cout << "GAUCHE " << gauche << "\n";
    std::cout << "TETE " << tete << "\n";
    return 0;
}
