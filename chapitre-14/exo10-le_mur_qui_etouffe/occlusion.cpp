#include <cmath>
#include <iostream>
#include <vector>

struct Point {
    long long x = 0;
    long long z = 0;
};

struct Mur {
    Point a;
    Point b;
};

// Signe du produit vectoriel (b - a) x (c - a) : de quel cote de ab est c.
static int orientation(const Point& a, const Point& b, const Point& c) {
    const long long v = (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
    return (v > 0) - (v < 0);
}

// c est-il dans la boite de ab (utile quand les trois points sont alignes) ?
static bool dansLaBoite(const Point& a, const Point& b, const Point& c) {
    const long long minX = a.x < b.x ? a.x : b.x, maxX = a.x < b.x ? b.x : a.x;
    const long long minZ = a.z < b.z ? a.z : b.z, maxZ = a.z < b.z ? b.z : a.z;
    return c.x >= minX && c.x <= maxX && c.z >= minZ && c.z <= maxZ;
}

// Les segments pq et rs se coupent-ils, ou se touchent-ils, meme par un bout ?
static bool seCoupent(const Point& p, const Point& q, const Point& r, const Point& s) {
    const int o1 = orientation(p, q, r);
    const int o2 = orientation(p, q, s);
    const int o3 = orientation(r, s, p);
    const int o4 = orientation(r, s, q);
    if (o1 != o2 && o3 != o4) {
        return true;
    }
    // Points alignes : un bout pose sur l'autre segment.
    if (o1 == 0 && dansLaBoite(p, q, r)) return true;
    if (o2 == 0 && dansLaBoite(p, q, s)) return true;
    if (o3 == 0 && dansLaBoite(r, s, p)) return true;
    if (o4 == 0 && dansLaBoite(r, s, q)) return true;
    return false;
}

static bool bloque(const Point& auditeur, const Point& cible, const std::vector<Mur>& murs) {
    for (const Mur& m : murs) {
        if (seCoupent(auditeur, cible, m.a, m.b)) {
            return true;
        }
    }
    return false;
}

int main() {
    long long e = 0;
    Point source;
    std::cin >> e >> source.x >> source.z;

    long long w = 0;
    std::cin >> w;
    std::vector<Mur> murs;
    for (long long i = 0; i < w; ++i) {
        Mur m;
        std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z;
        murs.push_back(m);
    }

    // Trois cibles : la source, puis decalee de e en x, puis de e en z.
    const Point cibles[3] = {
        source,
        Point{source.x + e, source.z},
        Point{source.x, source.z + e},
    };

    long long n = 0;
    std::cin >> n;
    long long sautUn = 0, sautTrois = 0;
    long long v1Precedent = 0, v3Precedent = 0;

    for (long long i = 1; i <= n; ++i) {
        Point auditeur;
        std::cin >> auditeur.x >> auditeur.z;

        long long b3 = 0;
        for (int r = 0; r < 3; ++r) {
            if (bloque(auditeur, cibles[r], murs)) {
                ++b3;
            }
        }
        const long long b1 = bloque(auditeur, cibles[0], murs) ? 1 : 0;

        // En milliemes : volume -70 %, coupure -90 % a occlusion pleine.
        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        const long long v3 = std::llround(1000.0 - 700.0 * b3 / 3.0);
        const long long c3 = 1000 - 300 * b3;

        if (i > 1) {
            const long long d1 = v1 > v1Precedent ? v1 - v1Precedent : v1Precedent - v1;
            const long long d3 = v3 > v3Precedent ? v3 - v3Precedent : v3Precedent - v3;
            if (d1 > sautUn) sautUn = d1;
            if (d3 > sautTrois) sautTrois = d3;
        }
        v1Precedent = v1;
        v3Precedent = v3;

        std::cout << i << " UN " << b1 << " " << v1 << " " << c1 << " TROIS " << b3 << " " << v3 << " " << c3 << "\n";
    }

    std::cout << "SAUT_MAX UN " << sautUn << " TROIS " << sautTrois << "\n";
    return 0;
}
