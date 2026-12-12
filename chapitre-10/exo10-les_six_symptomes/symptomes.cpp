#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    std::cin >> n;

    long long muettes = 0;
    for (long long i = 1; i <= n; ++i) {
        std::string fin, instant, pose, espace;
        long long g = 1, d = 1;
        std::cin >> fin >> g >> d >> instant >> pose >> espace;

        // Les symptomes sur un casque, dans l'ordre impose.
        std::vector<std::string> symptomes;
        if (fin == "JAMAIS") {
            symptomes.push_back("FIGE");
        }
        if (fin == "SI_RENDU") {
            symptomes.push_back("NE_REPART_PAS");
        }
        if (g == 0) {
            symptomes.push_back("OEIL_NOIR_G");
        }
        if (d == 0) {
            symptomes.push_back("OEIL_NOIR_D");
        }
        if (instant == "N") {
            symptomes.push_back("TREMBLE");
        }
        if (pose == "F") {
            symptomes.push_back("DE_TRAVERS");
        }
        if (espace == "L") {
            symptomes.push_back("DECALE");
        }

        std::cout << i << " CASQUE";
        if (symptomes.empty()) {
            std::cout << " AUCUN";
        }
        for (const std::string& s : symptomes) {
            std::cout << " " << s;
        }
        std::cout << "\n";

        // Le simulateur refuse une fin sans debut et avertit d'une chaine manquante.
        const bool dit = (fin != "TOUJOURS") || g == 0 || d == 0;
        std::cout << i << " SIMULATEUR " << (dit ? "DIT" : "MUET") << "\n";
        if (!symptomes.empty() && !dit) {
            ++muettes;
        }
    }

    std::cout << "MUETTES " << muettes << "\n";
    return 0;
}
