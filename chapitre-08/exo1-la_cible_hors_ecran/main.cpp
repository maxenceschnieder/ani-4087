#include <iostream>
#include <string>
#include <vector>

struct Cible {
    long long largeur;
    long long hauteur;
};

int main() {
    long long l = 0, h = 0, f = 1, n = 0;
    std::cin >> l >> h >> f >> n;
    if (f <= 0) {
        f = 1;
    }

    bool offscreen = false;
    std::vector<Cible> cibles;
    long long vers = 0;  // 0 : la fenetre
    long long zoneL = l;
    long long zoneH = h;
    std::vector<bool> tamponPris(static_cast<std::size_t>(f), false);
    long long numeroImage = 0;
    long long images = 0;
    bool bloque = false;

    for (long long i = 0; i < n; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        long long a = 0, b = 0;
        if (ordre == "allume") {
            std::string nom;
            std::cin >> nom;
            if (!bloque && nom == "OFFSCREEN") {
                offscreen = true;
            }
            continue;
        }
        if (ordre == "cible" || ordre == "taille") {
            std::cin >> a >> b;
        } else if (ordre == "vers") {
            std::cin >> a;
        }
        if (bloque) {
            continue;  // la boucle est figee jusqu'au bilan
        }

        if (ordre == "cible") {
            if (!offscreen) {
                std::cout << "CIBLE NULLE\n";
            } else {
                cibles.push_back(Cible{a, b});
                std::cout << "CIBLE " << cibles.size() << " " << a << " " << b << "\n";
            }
        } else if (ordre == "vers") {
            if (a == 0 || (a >= 1 && a <= static_cast<long long>(cibles.size()))) {
                vers = a;
            } else {
                std::cout << "VERS REFUSE\n";
            }
        } else if (ordre == "taille") {
            zoneL = a;
            zoneH = b;
        } else if (ordre == "image") {
            ++numeroImage;
            const std::size_t tampon = static_cast<std::size_t>((numeroImage - 1) % f);
            if (tamponPris[tampon]) {
                std::cout << "BLOQUE " << numeroImage << "\n";
                bloque = true;
                continue;
            }
            ++images;
            if (vers == 0) {
                std::cout << "IMAGE " << numeroImage << " FENETRE\n";
            } else {
                std::cout << "IMAGE " << numeroImage << " CIBLE " << vers << "\n";
                const Cible& c = cibles[static_cast<std::size_t>(vers - 1)];
                // Une zone plus large OU plus haute que la cible : le travail ne finit jamais.
                if (zoneL > c.largeur || zoneH > c.hauteur) {
                    tamponPris[tampon] = true;
                }
            }
        }
    }

    std::cout << "IMAGES " << images << "\n";
    std::cout << "ETAT " << (bloque ? "BLOQUE" : "LIBRE") << "\n";
    return 0;
}
