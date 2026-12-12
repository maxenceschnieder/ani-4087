#include <iostream>
#include <string>

int main() {
    long long t = 0;
    std::cin >> t;
    std::string signes;
    if (t > 0) {
        std::cin >> signes;
    }

    int precedent = 0;
    bool tenuAvec = false;
    bool tenuSans = false;
    bool parTerre = false;  // version SANS : l'objet est tombe
    long long prisesAvec = 0;
    long long prisesSans = 0;
    long long chutes = 0;
    long long coinces = 0;
    long long differences = 0;

    for (long long i = 1; i <= t; ++i) {
        const char signe = (static_cast<std::size_t>(i - 1) < signes.size())
                               ? signes[static_cast<std::size_t>(i - 1)]
                               : '0';
        const int active = (signe == 'x') ? 0 : 1;
        const int current = (signe == '1') ? 1 : 0;
        // changed se calcule meme pendant la coupure.
        const int changed = (current != precedent) ? 1 : 0;
        precedent = current;

        // Version AVEC : une action inactive ne change rien.
        if (active == 1) {
            if (current == 1 && changed == 1) {
                tenuAvec = true;
                ++prisesAvec;
            } else if (current == 0 && changed == 1) {
                tenuAvec = false;
            }
        }

        // Version SANS : la meme chose, sans le test de active.
        if (current == 1 && changed == 1) {
            if (!parTerre) {
                tenuSans = true;
                ++prisesSans;
            }
        } else if (current == 0 && changed == 1) {
            if (tenuSans && active == 0) {
                ++chutes;
                parTerre = true;
            }
            tenuSans = false;
        }

        if (signe == '0' && tenuAvec) {
            ++coinces;
        }
        if (tenuAvec != tenuSans) {
            ++differences;
        }
        std::cout << i << " " << (tenuAvec ? "TENU" : "LIBRE") << " " << (tenuSans ? "TENU" : "LIBRE") << "\n";
    }

    std::cout << "PRISES AVEC " << prisesAvec << "\n";
    std::cout << "PRISES SANS " << prisesSans << "\n";
    std::cout << "CHUTES SANS " << chutes << "\n";
    std::cout << "COINCES AVEC " << coinces << "\n";
    std::cout << "DIFFERENCES " << differences << "\n";
    return 0;
}
