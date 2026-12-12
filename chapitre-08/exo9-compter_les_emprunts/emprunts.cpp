#include <iostream>
#include <string>

// Chaine d'echange reduite a sa comptabilite : un drapeau et trois compteurs.
class Chaine {
public:
    explicit Chaine(long long images) : mImages(images > 0 ? images : 1) {}

    bool Acquire() {
        if (mEmpruntee) {
            ++mRefusees;
            return false;
        }
        mEmpruntee = true;
        ++mReussies;
        return true;
    }

    bool Release() {
        if (!mEmpruntee) {
            return false;
        }
        mEmpruntee = false;
        mProchaine = (mProchaine + 1) % mImages;
        ++mLiberations;
        return true;
    }

    long long Reussies() const { return mReussies; }
    long long Refusees() const { return mRefusees; }
    long long Liberations() const { return mLiberations; }

private:
    long long mImages;
    long long mProchaine = 0;
    bool mEmpruntee = false;
    long long mReussies = 0;
    long long mRefusees = 0;
    long long mLiberations = 0;
};

int main() {
    long long n = 1, trames = 0;
    std::cin >> n >> trames;
    Chaine chaine(n);
    long long premiereFuite = 0;

    for (long long t = 1; t <= trames; ++t) {
        std::string chemin;
        std::cin >> chemin;

        if (!chaine.Acquire()) {
            std::cout << t << " BLOQUEE\n";  // rien emprunte, rien a rendre
            continue;
        }
        if (chemin == "sortie") {
            // Sortie anticipee : l'image n'est jamais rendue.
            std::cout << t << " FUITE\n";
            if (premiereFuite == 0) {
                premiereFuite = t;
            }
            continue;
        }
        if (chemin == "double") {
            chaine.Acquire();  // refuse : une image est deja empruntee
            chaine.Release();
            std::cout << t << " DOUBLE\n";
            continue;
        }
        chaine.Release();  // normal : dessiner, puis rendre
        std::cout << t << " OK\n";
    }

    std::cout << "REUSSIES " << chaine.Reussies() << "\n";
    std::cout << "REFUSEES " << chaine.Refusees() << "\n";
    std::cout << "LIBERATIONS " << chaine.Liberations() << "\n";
    std::cout << "ECART " << (chaine.Reussies() - chaine.Liberations()) << "\n";
    if (premiereFuite == 0) {
        std::cout << "PREMIERE FUITE AUCUNE\n";
    } else {
        std::cout << "PREMIERE FUITE " << premiereFuite << "\n";
    }
    return 0;
}
