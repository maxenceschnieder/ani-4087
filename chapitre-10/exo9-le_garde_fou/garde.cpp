#include <iostream>
#include <string>

// Fausse session : un drapeau "trame ouverte" et trois compteurs.
class Session {
public:
    bool Wait() {
        if (mOuverte) {
            ++mRefus;
            return false;
        }
        return true;
    }

    bool Begin() {
        if (mOuverte) {
            ++mRefus;
            return false;
        }
        mOuverte = true;
        ++mDebuts;
        return true;
    }

    bool End() {
        if (!mOuverte) {
            ++mRefus;
            return false;
        }
        mOuverte = false;
        ++mFins;
        return true;
    }

    long long Debuts() const { return mDebuts; }
    long long Fins() const { return mFins; }
    long long Refus() const { return mRefus; }
    bool Ouverte() const { return mOuverte; }

private:
    bool mOuverte = false;
    long long mDebuts = 0;
    long long mFins = 0;
    long long mRefus = 0;
};

// Termine la trame dans son destructeur, quel que soit le chemin de sortie.
class GardeTrame {
public:
    explicit GardeTrame(Session& session) : mSession(session) {}
    ~GardeTrame() { mSession.End(); }

    // Un garde copie fermerait la trame deux fois.
    GardeTrame(const GardeTrame&) = delete;
    GardeTrame& operator=(const GardeTrame&) = delete;

private:
    Session& mSession;
};

// Boucle sans garde : End est ecrit en bas du corps, continue et return le sautent.
static long long BoucleSans(Session& session, const std::string& signes) {
    long long images = 0;
    for (char signe : signes) {
        const bool etat = session.Wait();
        session.Begin();
        if (!etat && (signe == 'N' || signe == 'C')) {
            signe = 'V';
        }
        if (signe == 'R') {
            return images;
        }
        if (signe == 'C') {
            continue;
        }
        if (signe == 'N') {
            ++images;
        }
        session.End();
    }
    return images;
}

// Boucle avec garde : le destructeur appelle End sur tous les chemins.
static long long BoucleAvec(Session& session, const std::string& signes) {
    long long images = 0;
    for (char signe : signes) {
        const bool etat = session.Wait();
        if (!session.Begin()) {
            continue;  // rien n'a ete ouvert par cette image
        }
        GardeTrame garde(session);
        if (!etat && (signe == 'N' || signe == 'C')) {
            signe = 'V';
        }
        if (signe == 'R') {
            return images;
        }
        if (signe == 'C') {
            continue;
        }
        if (signe == 'N') {
            ++images;
        }
    }
    return images;
}

static void Afficher(const char* nom, const Session& session, long long images) {
    std::cout << nom << " DEBUTS " << session.Debuts() << " FINS " << session.Fins()
              << " REFUS " << session.Refus() << " IMAGES " << images
              << " OUVERTE " << (session.Ouverte() ? "OUI" : "NON") << "\n";
}

int main() {
    long long t = 0;
    std::cin >> t;
    std::string signes;
    if (t > 0) {
        std::cin >> signes;
        if (static_cast<long long>(signes.size()) > t) {
            signes.resize(static_cast<std::size_t>(t));
        }
    }

    Session sans;
    const long long imagesSans = BoucleSans(sans, signes);
    Afficher("SANS", sans, imagesSans);

    Session avec;
    const long long imagesAvec = BoucleAvec(avec, signes);
    Afficher("AVEC", avec, imagesAvec);
    return 0;
}
