#include <iostream>
#include <string>
#include <vector>

// Un entier ne s'ecrit qu'avec des chiffres.
static bool entierDansBornes(const std::string& texte, long long minimum, long long maximum) {
    if (texte.empty() || texte.size() > 9) {
        return false;
    }
    long long valeur = 0;
    for (char ch : texte) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        valeur = valeur * 10 + (ch - '0');
    }
    return valeur >= minimum && valeur <= maximum;
}

static std::string normaliserEntier(const std::string& texte) {
    return std::to_string(std::stoll(texte));
}

struct Reglage {
    std::string cle;
    std::string valeur;
    bool choisi;
};

int main() {
    long long n = 0;
    std::cin >> n;

    // Les defauts prudents.
    std::vector<Reglage> reglages = {
        {"deplacement", "teleportation", false},
        {"rotation", "crans", false},
        {"angle", "30", false},
        {"vignettage", "modere", false},
        {"vitesse", "2500", false},
    };

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    for (long long i = 0; i < n; ++i) {
        std::string cle, valeur;
        if (!(std::cin >> cle >> valeur)) {
            break;
        }

        bool connue = true;
        bool permise = false;
        std::string retenue = valeur;
        if (cle == "deplacement") {
            permise = (valeur == "teleportation" || valeur == "continu");
        } else if (cle == "rotation") {
            permise = (valeur == "crans" || valeur == "continue");
        } else if (cle == "angle") {
            permise = entierDansBornes(valeur, 15, 90);
        } else if (cle == "vignettage") {
            permise = (valeur == "aucun" || valeur == "leger" || valeur == "modere" || valeur == "fort");
        } else if (cle == "vitesse") {
            permise = entierDansBornes(valeur, 1000, 3000);
        } else {
            connue = false;
        }

        if (!connue) {
            inconnues.push_back(cle);
            continue;
        }
        if (!permise) {
            // La cle refusee garde son defaut.
            refuses.push_back(cle);
            continue;
        }
        if (cle == "angle" || cle == "vitesse") {
            retenue = normaliserEntier(valeur);
        }
        for (Reglage& r : reglages) {
            if (r.cle == cle) {
                r.valeur = retenue;
                r.choisi = true;
            }
        }
    }

    for (const Reglage& r : reglages) {
        std::cout << r.cle << " " << r.valeur << (r.choisi ? " CHOISI" : " DEFAUT") << "\n";
    }
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    if (refuses.empty()) {
        std::cout << "REFUSES AUCUN\n";
    } else {
        std::cout << "REFUSES";
        for (const std::string& cle : refuses) {
            std::cout << " " << cle;
        }
        std::cout << "\n";
    }
    if (inconnues.empty()) {
        std::cout << "INCONNUES AUCUNE\n";
    } else {
        std::cout << "INCONNUES";
        for (const std::string& cle : inconnues) {
            std::cout << " " << cle;
        }
        std::cout << "\n";
    }
    return 0;
}
