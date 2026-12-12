#include <iostream>
#include <vector>

struct Pose {
    long long x = 0;
    long long y = 0;
    long long k = 0;
};

// Tourne (u, v) de k quarts de tour, sens inverse des aiguilles d'une montre.
static void tourner(long long u, long long v, long long k, long long& ru, long long& rv) {
    switch (((k % 4) + 4) % 4) {
        case 1: ru = -v; rv = u; break;
        case 2: ru = -u; rv = -v; break;
        case 3: ru = v; rv = -u; break;
        default: ru = u; rv = v; break;
    }
}

// A * B : la position de B tournee de A.k, ajoutee a celle de A.
static Pose composer(const Pose& a, const Pose& b) {
    Pose r;
    long long rx = 0, ry = 0;
    tourner(b.x, b.y, a.k, rx, ry);
    r.x = a.x + rx;
    r.y = a.y + ry;
    r.k = (a.k + b.k) % 4;
    return r;
}

static Pose inverse(const Pose& a) {
    Pose r;
    r.k = (4 - a.k % 4) % 4;
    tourner(-a.x, -a.y, r.k, r.x, r.y);
    return r;
}

int main() {
    long long m = 0, t = 0;
    std::cin >> m >> t;
    std::vector<Pose> objets(static_cast<std::size_t>(m > 0 ? m : 0));
    for (Pose& o : objets) {
        std::cin >> o.x >> o.y >> o.k;
    }

    long long tenu = 0;  // numero de l'objet tenu, 0 si aucun
    Pose attache;
    int bPrecedent = 0;
    long long saisies = 0;
    long long ratees = 0;

    for (long long i = 1; i <= t; ++i) {
        Pose paume;
        int b = 0;
        std::cin >> paume.x >> paume.y >> paume.k >> b;

        bool rate = false;
        if (b == 1 && bPrecedent == 0) {
            // L'objet le plus proche, a 150 mm au plus ; a egalite, le plus petit numero.
            long long meilleur = 0;
            long long meilleureDistance = 0;
            for (std::size_t j = 0; j < objets.size(); ++j) {
                const long long dx = objets[j].x - paume.x;
                const long long dy = objets[j].y - paume.y;
                const long long d2 = dx * dx + dy * dy;
                if (d2 <= 22500 && (meilleur == 0 || d2 < meilleureDistance)) {
                    meilleur = static_cast<long long>(j) + 1;
                    meilleureDistance = d2;
                }
            }
            if (meilleur != 0) {
                tenu = meilleur;
                // L'attache se calcule une seule fois, a la saisie.
                attache = composer(inverse(paume), objets[static_cast<std::size_t>(meilleur - 1)]);
                ++saisies;
            } else {
                rate = true;
                ++ratees;
            }
        } else if (b == 0 && bPrecedent == 1) {
            tenu = 0;  // l'objet reste ou il est
        }
        bPrecedent = b;

        if (rate) {
            std::cout << i << " RATE\n";
        } else if (tenu != 0) {
            Pose& objet = objets[static_cast<std::size_t>(tenu - 1)];
            objet = composer(paume, attache);
            std::cout << i << " TIENT " << tenu << " " << objet.x << " " << objet.y << " " << objet.k << "\n";
        } else {
            std::cout << i << " LIBRE\n";
        }
    }

    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "RATEES " << ratees << "\n";
    for (std::size_t j = 0; j < objets.size(); ++j) {
        std::cout << "OBJET " << (j + 1) << " " << objets[j].x << " " << objets[j].y << " " << objets[j].k << "\n";
    }
    return 0;
}
