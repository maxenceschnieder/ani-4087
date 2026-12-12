#include <iostream>
#include <string>

struct Chaine {
    long long index = 0;
    bool empruntee = false;
};

int main() {
    long long k = 1, n = 0;
    std::cin >> k >> n;
    if (k <= 0) {
        k = 1;
    }

    bool ouverte = false;
    Chaine gauche;
    Chaine droite;
    long long journal = 0;
    long long avertissements = 0;
    long long silencieux = 0;

    for (long long i = 1; i <= n; ++i) {
        std::string appel;
        if (!(std::cin >> appel)) {
            break;
        }
        std::string reponse;

        if (appel == "wait") {
            if (ouverte) {
                reponse = "REFUSE";
                ++journal;
            } else {
                reponse = "OK";
            }
        } else if (appel == "begin") {
            if (ouverte) {
                reponse = "REFUSE";
                ++journal;
            } else {
                reponse = "OK";
                ouverte = true;
            }
        } else if (appel == "acquire" || appel == "release") {
            std::string oeil;
            std::cin >> oeil;
            Chaine& c = (oeil == "G") ? gauche : droite;
            if (appel == "acquire") {
                if (c.empruntee) {
                    reponse = "REFUSE";
                    ++silencieux;
                } else {
                    reponse = "OK " + std::to_string(c.index);
                    c.empruntee = true;
                }
            } else {
                if (!c.empruntee) {
                    reponse = "REFUSE";
                    ++silencieux;
                } else {
                    reponse = "OK";
                    c.index = (c.index + 1) % k;
                    c.empruntee = false;
                }
            }
        } else if (appel == "end") {
            std::string premier;
            std::cin >> premier;
            const bool projection = (premier != "-");
            long long g = 0, d = 0;
            if (projection) {
                g = std::stoll(premier);
                std::cin >> d;
            }

            if (!ouverte) {
                reponse = "REFUSE AUCUNE";
                ++journal;
            } else if (projection && g == 1 && gauche.empruntee) {
                reponse = "REFUSE ACQUISE G";
                ++journal;
                ouverte = false;  // la trame se ferme quand meme
            } else if (projection && d == 1 && droite.empruntee) {
                reponse = "REFUSE ACQUISE D";
                ++journal;
                ouverte = false;
            } else {
                ouverte = false;
                reponse = "OK";
                if (projection && (g == 0 || d == 0)) {
                    reponse += " AVERT";
                    if (g == 0) {
                        reponse += " G";
                        ++avertissements;
                    }
                    if (d == 0) {
                        reponse += " D";
                        ++avertissements;
                    }
                }
            }
        }

        std::cout << i << " " << appel << " " << reponse << "\n";
    }

    std::cout << "JOURNAL " << journal << "\n";
    std::cout << "AVERTISSEMENTS " << avertissements << "\n";
    std::cout << "SILENCIEUX " << silencieux << "\n";
    return 0;
}
