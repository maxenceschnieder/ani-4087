#include <iostream>
#include <string>

int main() {
    long long n = 0;
    std::cin >> n;

    long long prochainePoignee = 101;
    long long courante = 0;  // poignee de la cible courante, 0 avant la premiere
    long long index0 = 0;    // ce que la chaine a range a l'index 0
    long long numeroImage = 0;
    long long affichees = 0;
    long long noires = 0;
    long long perimees = 0;

    for (long long i = 0; i < n; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "cible") {
            long long w = 0, h = 0;
            std::cin >> w >> h;
            courante = prochainePoignee++;
            std::cout << "CIBLE " << courante << " " << w << " " << h << "\n";
        } else if (ordre == "chaine") {
            index0 = 0;  // une chaine neuve n'a rien range
        } else if (ordre == "enregistre") {
            index0 = courante;
        } else if (ordre == "image") {
            ++numeroImage;
            if (index0 == 0) {
                std::cout << "IMAGE " << numeroImage << " NOIR\n";
                ++noires;
            } else if (index0 == courante) {
                std::cout << "IMAGE " << numeroImage << " AFFICHE " << index0 << "\n";
                ++affichees;
            } else {
                std::cout << "IMAGE " << numeroImage << " PERIMEE " << index0 << "\n";
                ++perimees;
            }
        }
    }

    std::cout << "AFFICHEES " << affichees << "\n";
    std::cout << "NOIRES " << noires << "\n";
    std::cout << "PERIMEES " << perimees << "\n";
    return 0;
}
