#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

class Capteur {
public:
    Capteur(const std::string& nom, const std::string& unite)
        : nom(nom), unite(unite) {}

    virtual ~Capteur() = default;

    const std::string& getNom() const {
        return nom;
    }

    const std::string& getUnite() const {
        return unite;
    }

    virtual double lireValeur() = 0;

private:
    std::string nom;
    std::string unite;
};

class Accelerometre : public Capteur {
public:
    Accelerometre(const std::string& nom, const std::string& unite)
        : Capteur(nom, unite), generateur(std::random_device{}()), distribution(0.0, 10.0) {}

    double lireValeur() override {
        return distribution(generateur);
    }

private:
    std::mt19937 generateur;
    std::uniform_real_distribution<double> distribution;
};

class AnalyseurVibration {
public:
    AnalyseurVibration() {
        buffer.reserve(CAPACITE_BUFFER);
    }

    void ajouterMesure(double v) {
        if (buffer.size() < CAPACITE_BUFFER) {
            buffer.push_back(v);
            return;
        }

        std::rotate(buffer.begin(), buffer.begin() + 1, buffer.end());
        buffer.back() = v;
    }

    double calculerMoyenne() const {
        if (buffer.empty()) {
            return 0.0;
        }

        const double somme = std::accumulate(buffer.begin(), buffer.end(), 0.0);
        return somme / static_cast<double>(buffer.size());
    }

    double detecterPic() const {
        if (buffer.empty()) {
            return 0.0;
        }

        return *std::max_element(buffer.begin(), buffer.end());
    }

    bool estEnDanger(double seuil) const {
        const auto nbDepassements = std::count_if(buffer.begin(), buffer.end(),
                                                  [seuil](double valeur) { return valeur > seuil; });
        return nbDepassements > 3;
    }

private:
    static constexpr std::size_t CAPACITE_BUFFER = 10;
    std::vector<double> buffer;
};

int main() {
    Accelerometre capteur("Accelo M1", "g");
    AnalyseurVibration analyseur;

    std::cout << std::fixed << std::setprecision(2);

    for (int i = 1; i <= 20; ++i) {
        const double mesure = capteur.lireValeur();
        analyseur.ajouterMesure(mesure);

        std::cout << "Cycle " << i
                  << " | mesure=" << mesure << ' ' << capteur.getUnite()
                  << " | moyenne=" << analyseur.calculerMoyenne()
                  << " | pic=" << analyseur.detecterPic() << '\n';

        if (analyseur.estEnDanger(8.0)) {
            std::cout << "ALERTE : Vibrations critiques detectees !" << '\n';
        }
    }

    return 0;
}
