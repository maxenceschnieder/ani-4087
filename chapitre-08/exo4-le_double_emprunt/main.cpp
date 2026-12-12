#include <iostream>
#include <string>

int main() {
    unsigned long long n = 1, v = 0;
    long long ordres = 0;
    std::cin >> n >> v >> ordres;
    if (n == 0) {
        n = 1;
    }

    // Une variable par lettre, toutes a v au depart (v tient sur 32 bits non signes).
    unsigned long long variables[26];
    for (unsigned long long& x : variables) {
        x = v;
    }
    unsigned long long prochaine = 0;
    bool empruntee = false;

    for (long long i = 0; i < ordres; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "acquire") {
            std::string nom;
            std::cin >> nom;
            const int lettre = (!nom.empty() && nom[0] >= 'a' && nom[0] <= 'z') ? nom[0] - 'a' : 0;
            unsigned long long& x = variables[lettre];
            if (empruntee) {
                // Refuse : la variable n'est pas touchee.
                std::cout << "ACQUIRE FAUX " << nom << " " << x << "\n";
            } else {
                x = prochaine;
                empruntee = true;
                std::cout << "ACQUIRE VRAI " << nom << " " << x << "\n";
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE FAUX\n";
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                std::cout << "RELEASE VRAI\n";
            }
        } else if (ordre == "last") {
            std::cout << "LAST " << ((prochaine + n - 1) % n) << "\n";
        }
    }

    std::cout << "EMPRUNTEE " << (empruntee ? "OUI" : "NON") << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";
    return 0;
}
