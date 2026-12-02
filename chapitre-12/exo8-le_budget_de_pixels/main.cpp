#include <iostream>
#include <string>
#include <vector>

struct Configuration {
    std::string nom;
    long long debit;
};

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<Configuration> configs;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long w = 0, h = 0, y = 0, f = 0;
        if (!(std::cin >> nom >> w >> h >> y >> f)) {
            break;
        }
        configs.push_back(Configuration{nom, w * h * y * f});
    }
    if (configs.empty()) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    for (const Configuration& c : configs) {
        std::cout << c.nom << " DEBIT " << c.debit << "\n";
    }

    const long long reference = configs[0].debit;
    for (const Configuration& c : configs) {
        std::cout << "RAPPORT " << c.nom << " ";
        if (reference == 0) {
            std::cout << 0 << "\n";
        } else {
            std::cout << (c.debit * 100 / reference) << "\n";
        }
    }

    std::size_t gourmand = 0;
    for (std::size_t i = 1; i < configs.size(); ++i) {
        if (configs[i].debit > configs[gourmand].debit) {
            gourmand = i;
        }
    }
    std::cout << "PLUS_GOURMAND " << configs[gourmand].nom << "\n";
    return 0;
}
