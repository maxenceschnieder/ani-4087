#include <iostream>
#include <string>

int main() {
    long long n = 1, ordres = 0;
    std::cin >> n >> ordres;
    if (n <= 0) {
        n = 1;
    }

    long long prochaine = 0;
    bool empruntee = false;
    long long index = 0;          // l'image empruntee
    bool dessinee = false;        // l'image empruntee a recu un draw
    bool rendueDepuis = false;    // une image rendue depuis la derniere soumission
    bool derniereDessinee = false;

    long long soumises = 0;
    long long refus = 0;
    long long horsEmprunt = 0;

    for (long long i = 0; i < ordres; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "acquire") {
            if (empruntee) {
                std::cout << "ACQUIRE REFUSE\n";
                ++refus;
            } else {
                empruntee = true;
                index = prochaine;
                dessinee = false;
                std::cout << "ACQUIRE " << index << "\n";
            }
        } else if (ordre == "draw") {
            if (empruntee) {
                dessinee = true;
                std::cout << "DRAW " << index << "\n";
            } else {
                std::cout << "DRAW HORS EMPRUNT\n";
                ++horsEmprunt;
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE REFUSE\n";
                ++refus;
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                rendueDepuis = true;
                derniereDessinee = dessinee;
                std::cout << "RELEASE OK\n";
            }
        } else if (ordre == "submit") {
            if (empruntee) {
                std::cout << "SUBMIT REFUSE EMPRUNTEE\n";
                ++refus;
            } else if (!rendueDepuis) {
                std::cout << "SUBMIT REFUSE RIEN\n";
                ++refus;
            } else {
                // La derniere image relachee : on recule d'un cran.
                const long long j = (prochaine + n - 1) % n;
                std::cout << "SUBMIT " << j << (derniereDessinee ? "" : " VIDE") << "\n";
                rendueDepuis = false;
                ++soumises;
            }
        }
    }

    std::cout << "SOUMISES " << soumises << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "HORS EMPRUNT " << horsEmprunt << "\n";
    return 0;
}
