#include <iostream>
#include <string>

int main() {
    long long t = 0;
    std::cin >> t;
    std::string signes;
    if (t > 0) {
        std::cin >> signes;
    }

    int precedent = 0;  // current avant l'image 1
    long long appuis = 0;
    long long relaches = 0;
    long long fauxRelaches = 0;
    long long tenues = 0;

    for (long long i = 1; i <= t; ++i) {
        const char signe = (static_cast<std::size_t>(i - 1) < signes.size())
                               ? signes[static_cast<std::size_t>(i - 1)]
                               : '0';
        const int active = (signe == 'x') ? 0 : 1;
        // Une action inactive vaut toujours 0, comme un bouton relache.
        const int current = (signe == '1') ? 1 : 0;
        const int changed = (current != precedent) ? 1 : 0;
        precedent = current;

        if (current == 1 && changed == 1) {
            ++appuis;
        }
        if (current == 0 && changed == 1) {
            ++relaches;
            if (active == 0) {
                ++fauxRelaches;
            }
        }
        if (current == 1) {
            ++tenues;
        }
        std::cout << i << " " << current << " " << changed << " " << active << "\n";
    }

    std::cout << "APPUIS " << appuis << "\n";
    std::cout << "RELACHES " << relaches << "\n";
    std::cout << "FAUX RELACHES " << fauxRelaches << "\n";
    std::cout << "TENUES " << tenues << "\n";
    return 0;
}
