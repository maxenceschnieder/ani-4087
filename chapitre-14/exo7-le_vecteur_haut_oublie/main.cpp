#include <iostream>
#include <string>

struct Vec {
    long long x = 0;
    long long y = 0;
    long long z = 0;
};

static long long scalaire(const Vec& a, const Vec& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produit vectoriel dans l'ordre a puis b : l'avant puis le haut donnent la droite.
static Vec vectoriel(const Vec& a, const Vec& b) {
    Vec r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static bool estNul(const Vec& v) {
    return v.x == 0 && v.y == 0 && v.z == 0;
}

static std::string signe(long long valeur, const char* positif, const char* negatif, const char* nul) {
    if (valeur > 0) {
        return positif;
    }
    if (valeur < 0) {
        return negatif;
    }
    return nul;
}

int main() {
    long long n = 0;
    std::cin >> n;

    long long incomplets = 0;
    for (long long i = 1; i <= n; ++i) {
        Vec f, u, s;
        std::cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z;

        const Vec r = vectoriel(f, u);
        const std::string cote = estNul(r) ? "SANS_DROITE" : signe(scalaire(s, r), "DROITE", "GAUCHE", "MILIEU");
        const std::string haut = estNul(u) ? "INCONNU" : signe(scalaire(s, u), "DESSUS", "DESSOUS", "NIVEAU");
        const std::string avant = signe(scalaire(s, f), "DEVANT", "DERRIERE", "TRAVERS");

        if (estNul(r) || estNul(u)) {
            ++incomplets;  // une seule fois, meme si les deux manquent
        }
        std::cout << i << " " << cote << " " << haut << " " << avant << "\n";
    }

    std::cout << "INCOMPLETS " << incomplets << " SUR " << (n > 0 ? n : 0) << "\n";
    return 0;
}
