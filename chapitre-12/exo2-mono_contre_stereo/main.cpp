#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    std::cin >> n;

    long long mono = 0;
    long long stereo = 0;
    std::vector<std::string> doublent;
    for (long long i = 0; i < n; ++i) {
        std::string nom, p;
        long long coutTache = 0;
        if (!(std::cin >> nom >> coutTache >> p)) {
            break;
        }
        mono += coutTache;
        if (p == "V") {
            stereo += 2 * coutTache;
            doublent.push_back(nom);
        } else {
            stereo += coutTache;
        }
    }

    const long long naif = 2 * mono;

    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        std::cout << "RAPPORT " << (stereo * 100 / mono) << "\n";
    }
    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << (naif - stereo) << "\n";
    if (doublent.empty()) {
        std::cout << "DOUBLENT AUCUN\n";
    } else {
        std::cout << "DOUBLENT";
        for (const std::string& nom : doublent) {
            std::cout << " " << nom;
        }
        std::cout << "\n";
    }
    return 0;
}
