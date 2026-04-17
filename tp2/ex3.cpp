#include <iostream>
#include <limits>
#include <string>

using namespace std;

class Personnel {
private:
	string nom;
	string position;
	double salaire;

public:
	Personnel() : nom("Inconnu"), position("Non definie"), salaire(0.0) {}

	Personnel(const string& n, const string& p, double s)
		: nom(n), position(p), salaire(s) {}

	void saisie_personnel() {
		cout << "Nom: ";
		getline(cin >> ws, nom);

		cout << "Position: ";
		getline(cin, position);

		cout << "Salaire: ";
		cin >> salaire;
	}

	void affiche_personnel() const {
		cout << "Nom: " << nom << '\n';
		cout << "Position: " << position << '\n';
		cout << "Salaire: " << salaire << '\n';
	}

	friend void affiche_externe(Personnel p);
};

void affiche_externe(Personnel p) {
	cout << "\n[Affichage externe Personnel]" << '\n';
	p.affiche_personnel();
}

class Patron : public Personnel {
private:
	double ba; 
	string mv;   

public:
	Patron() : Personnel(), ba(0.0), mv("Non definie") {}

	Patron(const string& n, const string& p, double s, double bonus, const string& marque)
		: Personnel(n, p, s), ba(bonus), mv(marque) {}

	void saisie_patron() {
		saisie_personnel();

		cout << "Bonus annuel: ";
		cin >> ba;

		cout << "Marque voiture de fonction: ";
		getline(cin >> ws, mv);
	}

	void affiche_patron() const {
		cout << "\n--- Informations Patron ---" << '\n';
		affiche_personnel();
		cout << "Bonus annuel: " << ba << '\n';
		cout << "Marque voiture de fonction: " << mv << '\n';
	}
};

int main() {
	Personnel p1;
	Patron patron1;

	cout << "=== Saisie Personnel ===" << '\n';
	p1.saisie_personnel();

	cout << "\n=== Affichage Personnel ===" << '\n';
	p1.affiche_personnel();

	affiche_externe(p1);

	cout << "\n=== Saisie Patron ===" << '\n';
	patron1.saisie_patron();

	cout << "\n=== Affichage Patron ===" << '\n';
	patron1.affiche_patron();

	return 0;
}
