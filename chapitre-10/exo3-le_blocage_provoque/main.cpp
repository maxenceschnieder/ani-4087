#include <iostream>
#include <string>

int main() {
    std::string facon;
    long long t = 0;
    std::cin >> facon >> t;
    std::string signes;
    if (t > 0) {
        std::cin >> signes;
    }

    bool ouverte = false;  // drapeau de la session
    long long rendues = 0;
    long long perdues = 0;
    long long erreurs = 0;
    long long premierRefus = 0;

    for (long long i = 1; i <= t; ++i) {
        const bool signe = (static_cast<std::size_t>(i - 1) < signes.size()) &&
                           signes[static_cast<std::size_t>(i - 1)] == '1';
        bool rendre = false;  // etat neuf

        std::string w = "OK";
        if (ouverte) {
            w = "REFUSE";
            ++erreurs;
            if (premierRefus == 0) {
                premierRefus = i;
            }
        } else {
            rendre = signe;
        }

        std::string b = "OK";
        if (ouverte) {
            b = "REFUSE";
            ++erreurs;
        } else {
            ouverte = true;
        }

        if (rendre) {
            ++rendues;
        } else if (signe) {
            ++perdues;
        }

        std::string e = "-";
        const bool appelleFin = (facon == "TOUJOURS") || rendre;
        if (appelleFin) {
            if (ouverte) {
                e = "OK";
                ouverte = false;
            } else {
                e = "REFUSE";
                ++erreurs;
            }
        }

        std::cout << i << " " << w << " " << b << " " << (rendre ? "OUI" : "NON") << " " << e << "\n";
    }

    std::cout << "RENDUES " << rendues << "\n";
    std::cout << "PERDUES " << perdues << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    if (premierRefus == 0) {
        std::cout << "PREMIER REFUS AUCUN\n";
    } else {
        std::cout << "PREMIER REFUS " << premierRefus << "\n";
    }
    return 0;
}
