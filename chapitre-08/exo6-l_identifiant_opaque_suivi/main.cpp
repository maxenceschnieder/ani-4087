#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::uint64_t n = 1;
    long long ordres = 0;
    std::cin >> n >> ordres;

    // La chaine range des entiers de 64 bits sans savoir ce qu'ils designent.
    std::vector<std::uint64_t> emplacements(static_cast<std::size_t>(n), 0);
    std::set<std::uint64_t> textures;
    long long mortes = 0;
    long long larges = 0;

    for (long long i = 0; i < ordres; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "cree") {
            std::uint64_t h = 0;
            std::cin >> h;
            textures.insert(h);
        } else if (ordre == "detruit") {
            std::uint64_t h = 0;
            std::cin >> h;
            textures.erase(h);  // l'emplacement garde le vieux nombre
        } else if (ordre == "set") {
            std::uint64_t index = 0, h = 0;
            std::cin >> index >> h;
            if (index >= n) {
                std::cout << "SET IGNORE " << index << "\n";
            } else {
                emplacements[static_cast<std::size_t>(index)] = h;
                if (h > 4294967295ULL) {
                    ++larges;
                }
            }
        } else if (ordre == "get") {
            std::uint64_t index = 0;
            std::cin >> index;
            const std::uint64_t h = (index < n) ? emplacements[static_cast<std::size_t>(index)] : 0;
            std::cout << "GET " << index << " " << h;
            if (h == 0) {
                std::cout << " VIDE\n";
            } else if (textures.count(h)) {
                std::cout << " VIVANTE\n";
            } else {
                std::cout << " MORTE\n";
                ++mortes;
            }
        }
    }

    std::cout << "MORTES " << mortes << "\n";
    std::cout << "LARGES " << larges << "\n";
    return 0;
}
