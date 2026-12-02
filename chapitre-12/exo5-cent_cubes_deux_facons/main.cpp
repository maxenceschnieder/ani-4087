#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long n;
};

int main() {
    long long e = 0, m = 1, c = 0;
    std::cin >> e >> m >> c;
    if (m <= 0) {
        m = 1;
    }

    long long n = 0;
    std::cin >> n;

    // Groupes par maillage ET materiau, dans l'ordre du premier objet.
    std::vector<Groupe> groupes;
    std::map<std::pair<std::string, std::string>, std::size_t> indices;
    long long objets = 0;
    for (long long i = 0; i < n; ++i) {
        std::string maillage, materiau;
        if (!(std::cin >> maillage >> materiau)) {
            break;
        }
        ++objets;
        const std::pair<std::string, std::string> cle(maillage, materiau);
        auto it = indices.find(cle);
        if (it == indices.end()) {
            indices[cle] = groupes.size();
            groupes.push_back(Groupe{maillage, materiau, 1});
        } else {
            ++groupes[it->second].n;
        }
    }

    long long sommeK = 0;
    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    }
    for (const Groupe& g : groupes) {
        const long long k = (g.n + m - 1) / m;  // arrondi a l'entier superieur
        sommeK += k;
        std::cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.n
                  << " ORDRES " << k << "\n";
    }

    const long long o1 = e * objets;
    const long long o2 = e * sommeK;
    const long long x1 = o1 * c;
    const long long x2 = o2 * c;
    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << "\n";
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << "\n";
    std::cout << "GAIN " << (x1 - x2) << "\n";
    return 0;
}
