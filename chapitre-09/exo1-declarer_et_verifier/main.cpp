#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Action {
    std::string nom;
};

int main() {
    const std::map<std::string, int> numeros = {
        {"SELECT", 0}, {"GRAB", 1}, {"MENU", 2}, {"MOVE", 3}, {"AIM_POSE", 4},
        {"GRIP_POSE", 5}, {"HAPTIC", 6}, {"SELECT_LEFT", 7}, {"GRAB_LEFT", 8},
        {"AIM_POSE_LEFT", 9}, {"GRIP_POSE_LEFT", 10}, {"HAPTIC_LEFT", 11}, {"MOVE_RIGHT", 12},
    };

    long long n = 0;
    std::cin >> n;

    std::vector<Action> actions;
    std::set<std::string> nomsVus;
    bool attache = false;
    unsigned long long attachees = 0;  // k : les actions connues de la session
    long long doublons = 0;

    for (long long i = 0; i < n; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "cree") {
            std::string nom, type, usage;
            std::cin >> nom >> type >> usage;
            actions.push_back(Action{nom});
            // Le nom ne sert qu'au journal : un nom repete a quand meme son handle.
            if (!nomsVus.insert(nom).second) {
                ++doublons;
            }
            const auto it = numeros.find(usage);
            const int u = (it == numeros.end()) ? -1 : it->second;
            std::cout << "ACTION " << actions.size() << " " << nom << " " << type << " " << u << "\n";
        } else if (ordre == "attache") {
            if (attache) {
                std::cout << "ATTACHE REFUSE\n";
            } else {
                attache = true;
                attachees = actions.size();
                std::cout << "ATTACHE " << attachees << "\n";
            }
        } else if (ordre == "lit") {
            unsigned long long h = 0;
            std::cin >> h;
            if (h == 0 || h > actions.size()) {
                std::cout << "LIT " << h << " INVALIDE\n";
            } else if (!attache || h > attachees) {
                std::cout << "LIT " << h << " INCONNUE\n";
            } else {
                std::cout << "LIT " << h << " " << actions[static_cast<std::size_t>(h - 1)].nom << "\n";
            }
        }
    }

    std::cout << "ACTIONS " << actions.size() << "\n";
    std::cout << "ATTACHEES " << (attache ? attachees : 0) << "\n";
    std::cout << "NOMS EN DOUBLE " << doublons << "\n";
    return 0;
}
