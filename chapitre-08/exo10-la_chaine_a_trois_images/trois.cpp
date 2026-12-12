#include <iostream>

int main() {
    long long k = 0;
    std::cin >> k;

    for (long long s = 0; s < k; ++s) {
        long long n = 1, l = 0, t = 0;
        std::cin >> n >> l >> t;
        if (n <= 0) {
            n = 1;
        }

        std::cout << "CIBLES " << n << " " << l;
        long long conflits = 0;
        for (long long u = 1; u <= t; ++u) {
            const long long image = (u - 1) % n;
            std::cout << " " << image;

            // En conflit si l'une des L trames d'avant a soumis la meme image.
            bool conflit = false;
            for (long long avant = u - 1; avant >= 1 && avant >= u - l; --avant) {
                if ((avant - 1) % n == image) {
                    conflit = true;
                    break;  // une trame en conflit ne compte qu'une fois
                }
            }
            if (conflit) {
                ++conflits;
            }
        }
        std::cout << "\n";
        std::cout << "CONFLITS " << n << " " << l << " " << conflits << "\n";
    }
    return 0;
}
