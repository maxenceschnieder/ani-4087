#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Point {
    long long x = 0;
    long long y = 0;
    long long z = 0;
};

// Passe du repere de la tete a la salle : tourner (x, z) de k, puis ajouter la tete.
static Point versSalle(const Point& local, const Point& tete, long long k) {
    long long rx = local.x, rz = local.z;
    switch (((k % 4) + 4) % 4) {
        case 1: rx = local.z; rz = -local.x; break;
        case 2: rx = -local.x; rz = -local.z; break;
        case 3: rx = -local.z; rz = local.x; break;
        default: break;
    }
    return Point{tete.x + rx, tete.y + local.y, tete.z + rz};
}

static void afficher(const char* nom, const Point& p) {
    std::cout << nom << " " << p.x << " " << p.y << " " << p.z << "\n";
}

// Objet le plus proche a 150 mm au plus, 0 si aucun.
static long long plusProche(const Point& main, const std::vector<Point>& objets) {
    long long meilleur = 0;
    long long meilleureDistance = 0;
    for (std::size_t j = 0; j < objets.size(); ++j) {
        const long long dx = objets[j].x - main.x;
        const long long dy = objets[j].y - main.y;
        const long long dz = objets[j].z - main.z;
        const long long d2 = dx * dx + dy * dy + dz * dz;
        if (d2 <= 22500 && (meilleur == 0 || d2 < meilleureDistance)) {
            meilleur = static_cast<long long>(j) + 1;
            meilleureDistance = d2;
        }
    }
    return meilleur;
}

static void afficherSaisie(const char* nom, long long j) {
    std::cout << "SAISIE " << nom << " ";
    if (j == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << j << "\n";
    }
}

int main() {
    // Dans le repere de la tete : x a droite, y en haut, l'avant vers les z negatifs.
    const Point paumeDroite{180, -300, -250};
    const Point viseeDroite{180, -250, -400};
    // Main gauche : x change de signe, AVANT la rotation.
    const Point paumeGauche{-paumeDroite.x, paumeDroite.y, paumeDroite.z};
    const Point viseeGauche{-viseeDroite.x, viseeDroite.y, viseeDroite.z};

    long long h = 0, m = 0;
    std::cin >> h >> m;
    std::vector<Point> tetes;
    std::vector<long long> lacets;
    for (long long i = 0; i < h; ++i) {
        Point p;
        long long k = 0;
        std::cin >> p.x >> p.y >> p.z >> k;
        tetes.push_back(p);
        lacets.push_back(k);
    }
    std::vector<Point> objets(static_cast<std::size_t>(m > 0 ? m : 0));
    for (Point& o : objets) {
        std::cin >> o.x >> o.y >> o.z;
    }

    for (std::size_t i = 0; i < tetes.size(); ++i) {
        const Point pd = versSalle(paumeDroite, tetes[i], lacets[i]);
        const Point vd = versSalle(viseeDroite, tetes[i], lacets[i]);
        const Point pg = versSalle(paumeGauche, tetes[i], lacets[i]);
        const Point vg = versSalle(viseeGauche, tetes[i], lacets[i]);

        std::cout << "TETE " << (i + 1) << "\n";
        afficher("PAUME D", pd);
        afficher("VISEE D", vd);
        afficher("PAUME G", pg);
        afficher("VISEE G", vg);
        afficherSaisie("PAUME", plusProche(pd, objets));
        afficherSaisie("VISEE", plusProche(vd, objets));
    }

    // La distance paume-visee ne depend pas de la tete : on la prend dans son repere.
    const double dx = static_cast<double>(viseeDroite.x - paumeDroite.x);
    const double dy = static_cast<double>(viseeDroite.y - paumeDroite.y);
    const double dz = static_cast<double>(viseeDroite.z - paumeDroite.z);
    std::cout << "ECART " << std::llround(std::sqrt(dx * dx + dy * dy + dz * dz)) << "\n";
    return 0;
}
