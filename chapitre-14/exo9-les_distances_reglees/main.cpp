#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Configuration {
    std::string modele;
    double min = 1.0;
    double max = 2.0;
    double chute = 1.0;
};

static double borner(double g) {
    if (g < 0.0) {
        return 0.0;
    }
    if (g > 1.0) {
        return 1.0;
    }
    return g;
}

static double gain(const Configuration& c, double dist) {
    if (c.modele == "INVERSE") {
        if (dist < c.min) {
            return 1.0;
        }
        if (dist > c.max) {
            return 0.0;  // coupe seulement au-dela de max
        }
        return c.min / (c.min + c.chute * (dist - c.min));
    }
    if (c.modele == "LINEAIRE") {
        return borner(1.0 - c.chute * (dist - c.min) / (c.max - c.min));
    }
    if (c.modele == "EXPONENTIEL") {
        if (dist < c.min) {
            return 1.0;
        }
        return borner(std::pow(dist / c.min, -c.chute));
    }
    return 1.0;  // AUCUN
}

static void afficherMilliemes(long long m) {
    std::printf("%lld.%03lld", m / 1000, m % 1000);
}

int main() {
    long long k = 0;
    std::cin >> k;
    std::vector<Configuration> configurations;
    for (long long i = 0; i < k; ++i) {
        Configuration c;
        long long mn = 1, mx = 2, r = 100;
        std::cin >> c.modele >> mn >> mx >> r;
        c.min = static_cast<double>(mn);
        c.max = static_cast<double>(mx);
        c.chute = r / 100.0;  // centiemes : pas de division entiere
        configurations.push_back(c);
    }

    long long n = 0;
    std::cin >> n;
    std::vector<long long> distances;
    for (long long i = 0; i < n; ++i) {
        long long d = 0;
        std::cin >> d;
        distances.push_back(d);
    }

    for (std::size_t i = 0; i < configurations.size(); ++i) {
        long long plusGrand = 0;
        long long plusPetit = 0;
        bool premier = true;
        for (long long d : distances) {
            // Le gain arrondi au millieme : c'est lui qui s'affiche et qui compte pour l'ecart.
            const long long m = std::llround(gain(configurations[i], static_cast<double>(d)) * 1000.0);
            std::printf("%zu %lld ", i + 1, d);
            afficherMilliemes(m);
            std::printf("\n");
            if (premier || m > plusGrand) {
                plusGrand = m;
            }
            if (premier || m < plusPetit) {
                plusPetit = m;
            }
            premier = false;
        }
        std::printf("%zu ECART ", i + 1);
        afficherMilliemes(premier ? 0 : plusGrand - plusPetit);
        std::printf("\n");
    }
    return 0;
}
