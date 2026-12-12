#include <iostream>
#include <string>

int main() {
    long long t = 0;
    std::cin >> t;

    long long justes = 0;
    long long fautives = 0;
    for (long long image = 1; image <= t; ++image) {
        long long n = 0;
        std::cin >> n;

        // Chaque image repart de zero.
        bool attendu = false;
        bool commence = false;
        bool termine = false;
        bool vues = false;
        bool prisG = false;
        bool prisD = false;

        long long place = 0;
        std::string code;
        for (long long p = 1; p <= n; ++p) {
            std::string appel;
            std::cin >> appel;
            if (!code.empty()) {
                continue;  // apres la premiere faute, la suite est ignoree
            }

            std::string faute;
            if (termine) {
                faute = "APRES_END";
            } else if (appel == "WAIT") {
                if (commence) {
                    faute = "WAIT_APRES_BEGIN";
                } else {
                    attendu = true;
                }
            } else if (appel == "BEGIN") {
                if (!attendu) {
                    faute = "BEGIN_SANS_WAIT";
                } else if (commence) {
                    faute = "DOUBLE_BEGIN";
                } else {
                    commence = true;
                }
            } else if (appel == "VUES") {
                if (!attendu) {
                    faute = "VUES_SANS_WAIT";
                } else {
                    vues = true;
                }
            } else if (appel == "PREND_G" || appel == "PREND_D") {
                bool& pris = (appel == "PREND_G") ? prisG : prisD;
                if (!commence) {
                    faute = "PREND_SANS_BEGIN";
                } else if (!vues) {
                    faute = "PREND_SANS_VUES";
                } else if (pris) {
                    faute = "DOUBLE_PREND";
                } else {
                    pris = true;
                }
            } else if (appel == "LACHE_G" || appel == "LACHE_D") {
                bool& pris = (appel == "LACHE_G") ? prisG : prisD;
                if (!pris) {
                    faute = "LACHE_SANS_PREND";
                } else {
                    pris = false;
                }
            } else if (appel == "END") {
                if (!commence) {
                    faute = "END_SANS_BEGIN";
                } else if (prisG || prisD) {
                    faute = "END_IMAGE_PRISE";
                } else {
                    termine = true;
                }
            }

            if (!faute.empty()) {
                place = p;
                code = faute;
            }
        }

        if (code.empty() && !termine) {
            place = n + 1;
            code = "SANS_END";
        }

        if (code.empty()) {
            std::cout << image << " OK\n";
            ++justes;
        } else {
            std::cout << image << " FAUTE " << place << " " << code << "\n";
            ++fautives;
        }
    }

    std::cout << "JUSTES " << justes << "\n";
    std::cout << "FAUTIVES " << fautives << "\n";
    return 0;
}
