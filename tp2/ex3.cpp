#include <iostream>
#include <limits>
#include <string>
#include <vector>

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
		while (!(cin >> salaire)) {
			cout << "Saisie invalide. Entrez un salaire numerique: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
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

class ListePersonnel {
private:
	vector<Personnel> liste;

public:
	void remplir_liste_personnel() {
		char reponse = 'O';

		while (reponse == 'O' || reponse == 'o') {
			cout << "\nSaisie d'un personnel:" << '\n';
			Personnel p;
			p.saisie_personnel();
			liste.push_back(p);

			cout << "Voulez-vous continuer (O/N)? ";
			cin >> reponse;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	void afficher_liste_personnel() {
		if (liste.empty()) {
			cout << "\nLa liste du personnel est vide." << '\n';
			return;
		}

		cout << "\n===== Liste du personnel =====" << '\n';
		int index = 1;
		for (vector<Personnel>::iterator it = liste.begin(); it != liste.end(); ++it) {
			cout << "\nPersonnel " << index++ << ":" << '\n';
			it->affiche_personnel();
		}
	}
};

int main() {
	ListePersonnel liste_personnel;

	cout << "=== Remplissage de la liste du personnel ===" << '\n';
	liste_personnel.remplir_liste_personnel();

	cout << "\n=== Affichage de la liste du personnel ===" << '\n';
	liste_personnel.afficher_liste_personnel();

	return 0;
}
