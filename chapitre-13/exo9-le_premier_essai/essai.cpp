#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Segment {
    long long debut;
    long long fin;
    std::string genre;
    std::string risque;
};

static std::string risqueDe(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") {
        return "NUL";
    }
    if (genre == "CONSTANTE") {
        return "FAIBLE";
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    return "TRES_FORT";  // ROTATION et SUBI
}

int main() {
    long long dureeTotale = 0, n = 0;
    std::cin >> dureeTotale >> n;

    std::vector<long long> debuts;
    std::vector<std::string> genres;
    bool signeVu = false;
    long long instantSigne = 0;
    std::string genreSigne;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string type, genre;
        if (!(std::cin >> t >> type >> genre)) {
            break;
        }
        if (type == "MOUVEMENT") {
            debuts.push_back(t);
            genres.push_back(genre);
        } else if (type == "SIGNE" && !signeVu) {
            signeVu = true;
            instantSigne = t;
            genreSigne = genre;
        }
    }

    // Chaque mouvement dure jusqu'au suivant, ou jusqu'a la fin de l'essai.
    std::vector<Segment> segments;
    for (std::size_t k = 0; k < debuts.size(); ++k) {
        const long long fin = (k + 1 < debuts.size()) ? debuts[k + 1] : dureeTotale;
        segments.push_back(Segment{debuts[k], fin, genres[k], risqueDe(genres[k])});
    }

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    }
    for (const Segment& s : segments) {
        std::cout << "SEGMENT " << s.debut << " " << s.fin << " " << s.genre << " " << s.risque << "\n";
    }

    const long long arret = signeVu ? instantSigne : dureeTotale;
    if (signeVu) {
        std::cout << "PREMIER_SIGNE " << instantSigne << " " << genreSigne << "\n";
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }
    std::cout << "ARRET " << arret << "\n";

    // Secondes passees en risque FORT ou TRES_FORT avant l'arret.
    long long conflit = 0;
    for (const Segment& s : segments) {
        if (s.risque != "FORT" && s.risque != "TRES_FORT") {
            continue;
        }
        const long long fin = std::min(s.fin, arret);
        if (fin > s.debut) {
            conflit += fin - s.debut;
        }
    }
    std::cout << "CONFLIT " << conflit << "\n";
    std::cout << "DE_TROP " << (dureeTotale - arret) << "\n";
    return 0;
}
