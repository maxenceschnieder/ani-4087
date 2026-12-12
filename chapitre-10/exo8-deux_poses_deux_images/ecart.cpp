#include <cmath>
#include <iostream>

int main() {
    long long n = 0, d = 0;
    std::cin >> n >> d;

    long long sommePosition = 0;
    long long sommeAngle = 0;
    for (long long t = 1; t <= n; ++t) {
        long long x1 = 0, z1 = 0, a1 = 0, x2 = 0, z2 = 0, a2 = 0;
        std::cin >> x1 >> z1 >> a1 >> x2 >> z2 >> a2;

        const double dx = static_cast<double>(x2 - x1);
        const double dz = static_cast<double>(z2 - z1);
        const long long position = std::llround(std::sqrt(dx * dx + dz * dz));
        // L'ecart de lacet se compte sans son signe.
        const long long angle = (a2 >= a1) ? a2 - a1 : a1 - a2;

        sommePosition += position;
        sommeAngle += angle;
        std::cout << t << " POSITION " << position << " ANGLE " << angle << "\n";
    }

    if (n <= 0 || d <= 0) {
        std::cout << "AUCUNE\n";
        return 0;
    }
    // Valeurs positives : la division entiere arrondit a l'entier inferieur.
    std::cout << "MOYENNE POSITION " << (sommePosition / n) << "\n";
    std::cout << "MOYENNE ANGLE " << (sommeAngle / n) << "\n";
    // Des milliemes de degre par milliseconde sont des degres par seconde.
    std::cout << "VITESSE " << (sommeAngle / (n * d)) << "\n";
    return 0;
}
