#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    std::cin >> n;
    long long ox = 0;
    long long oz = 0;
    for (long long i = 0; i < n; ++i) {
        long long dx = 0, dz = 0;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx = 0, ty = 0, tz = 0;
    std::cin >> tx >> ty >> tz;
    long long m = 0;
    std::cin >> m;

    std::cout << "DECALAGE " << ox << " " << oz << "\n";
    if (m <= 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    // La camera est decalee dans les deux versions ; la hauteur jamais.
    const long long cx = tx + ox;
    const long long cy = ty;
    const long long cz = tz + oz;

    std::vector<std::string> decroches;
    for (long long i = 0; i < m; ++i) {
        std::string nom, type;
        long long x = 0, y = 0, z = 0;
        std::cin >> nom >> type >> x >> y >> z;

        long long jx = x, jy = y, jz = z;  // version juste, dans le monde
        if (type == "S") {
            jx = x + ox;
            jz = z + oz;
        }
        // Version a moitie : rien n'est decale, ni le suivi ni le decor.
        const long long mx = x, my = y, mz = z;

        const long long vjx = jx - cx, vjy = jy - cy, vjz = jz - cz;
        const long long vmx = mx - cx, vmy = my - cy, vmz = mz - cz;
        std::cout << nom << " JUSTE " << vjx << " " << vjy << " " << vjz
                  << " MOITIE " << vmx << " " << vmy << " " << vmz << "\n";

        if (vjx != vmx || vjy != vmy || vjz != vmz) {
            decroches.push_back(nom);
        }
    }

    if (decroches.empty()) {
        std::cout << "DECROCHES AUCUN\n";
    } else {
        std::cout << "DECROCHES";
        for (const std::string& nom : decroches) {
            std::cout << " " << nom;
        }
        std::cout << "\n";
    }
    return 0;
}
