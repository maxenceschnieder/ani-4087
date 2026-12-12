#include <iostream>

int main() {
    long long t = 0;
    std::cin >> t;

    int current = 0;
    int changed = 0;
    int active = 0;
    int pPrecedent = 0;
    long long appuisReels = 0;
    long long saisies = 0;
    long long refusees = 0;

    for (long long i = 1; i <= t; ++i) {
        int p = 0, f = 0;
        long long s = 0;
        std::cin >> p >> s >> f;

        for (long long appel = 0; appel < s; ++appel) {
            if (f == 0) {
                ++refusees;  // sans le focus, rien ne change
                continue;
            }
            changed = (p != current) ? 1 : 0;
            current = p;
            active = 1;
        }

        if (p == 1 && pPrecedent == 0) {
            ++appuisReels;
        }
        pPrecedent = p;

        const bool saisit = (current == 1 && changed == 1);
        if (saisit) {
            ++saisies;
        }
        std::cout << i << " " << current << " " << changed << " " << active << " "
                  << (saisit ? "SAISIT" : "-") << "\n";
    }

    std::cout << "APPUIS REELS " << appuisReels << "\n";
    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "SYNC REFUSEES " << refusees << "\n";
    return 0;
}
