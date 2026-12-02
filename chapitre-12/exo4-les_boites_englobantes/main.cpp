#include <iostream>
#include <vector>

struct Vue {
    long long cx;
    long long cz;
    long long k;
};

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

// Vrai si la boite [x0, x1] x [z0, z1] est eliminee par la vue.
static bool estEliminee(const Vue& vue, long long f,
                        long long x0, long long x1, long long z0, long long z1) {
    const long long coinsX[4] = {x0, x1, x0, x1};
    const long long coinsZ[4] = {z0, z0, z1, z1};
    int dehorsDroit = 0;
    int dehorsGauche = 0;
    int dehorsFond = 0;

    for (int c = 0; c < 4; ++c) {
        // On retranche la camera, puis on tourne de k quarts de tour.
        const long long px = coinsX[c] - vue.cx;
        const long long pz = coinsZ[c] - vue.cz;
        long long rx = px;
        long long rz = pz;
        if (vue.k == 1) {
            rx = pz;
            rz = -px;
        } else if (vue.k == 2) {
            rx = -px;
            rz = -pz;
        } else if (vue.k == 3) {
            rx = -pz;
            rz = px;
        }

        if (rx + rz > 0) {
            ++dehorsDroit;
        }
        if (rz - rx > 0) {
            ++dehorsGauche;
        }
        if (rz < -f) {
            ++dehorsFond;
        }
    }
    return dehorsDroit == 4 || dehorsGauche == 4 || dehorsFond == 4;
}

int main() {
    long long f = 0, v = 0;
    std::cin >> f >> v;

    std::vector<Vue> vues;
    for (long long j = 0; j < v; ++j) {
        Vue vue{0, 0, 0};
        std::cin >> vue.cx >> vue.cz >> vue.k;
        vue.k = ((vue.k % 4) + 4) % 4;
        vues.push_back(vue);
    }

    long long n = 0;
    std::cin >> n;
    std::vector<Objet> objets;
    for (long long i = 0; i < n; ++i) {
        Objet o{0, 0, 0, 0};
        std::cin >> o.x >> o.z >> o.hx >> o.hz;
        objets.push_back(o);
    }

    if (vues.empty()) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (std::size_t j = 0; j < vues.size(); ++j) {
        long long justesElimines = 0;
        long long oublisElimines = 0;
        for (const Objet& o : objets) {
            if (estEliminee(vues[j], f, o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz)) {
                ++justesElimines;
            }
            if (estEliminee(vues[j], f, -o.hx, o.hx, -o.hz, o.hz)) {
                ++oublisElimines;
            }
        }
        const long long total = static_cast<long long>(objets.size());
        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << justesElimines
                  << " DESSINES " << (total - justesElimines) << "\n";
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << oublisElimines
                  << " DESSINES " << (total - oublisElimines) << "\n";
    }
    return 0;
}
