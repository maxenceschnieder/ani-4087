#include <iostream>
#include <string>

int main() {
    long long n = 0, t = 0;
    std::cin >> n >> t;
    if (n <= 0 || n > 4) {
        std::cout << "CHAINE REFUSEE\n";
        return 0;
    }

    std::string signes;
    if (t > 0) {
        std::cin >> signes;
    }

    long long prochaine = 0;
    long long fins = 0;
    long long rendues = 0;
    long long sautees = 0;
    for (long long i = 1; i <= t; ++i) {
        const bool rendre = (static_cast<std::size_t>(i - 1) < signes.size()) &&
                            signes[static_cast<std::size_t>(i - 1)] == '1';
        if (rendre) {
            // Le lacet suit le numero de l'image, pas le nombre d'images rendues.
            const long long lacet = i - 1;
            const long long index = prochaine;
            prochaine = (prochaine + 1) % n;
            std::cout << i << " OUI 1 " << lacet << " " << index << "\n";
            ++rendues;
        } else {
            // Rien emprunte, l'anneau ne bouge pas ; la fin part avec zero couche.
            std::cout << i << " NON 0\n";
            ++sautees;
        }
        ++fins;  // une fin de trame a chaque image
    }

    std::cout << "FINS " << fins << "\n";
    std::cout << "RENDUES " << rendues << "\n";
    std::cout << "SAUTEES " << sautees << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";
    return 0;
}
