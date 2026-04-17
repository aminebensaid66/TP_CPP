#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

class Capteur {
public:
	bool detecter() {
		int reponse;
		cout << "Bouteille detectee ? (1 = Oui, 0 = Non) : ";
		cin >> reponse;
		return reponse == 1;
	}
};

enum class Etat {
	Attente,
	Remplissage,
	Fin,
	Defaut
};

class Vanne {
private:
	bool ouverte;

public:
	Vanne() : ouverte(false) {}

	void ouvrir() {
		ouverte = true;
		cout << "Vanne ouverte." << endl;
	}

	void fermer() {
		ouverte = false;
		cout << "Vanne fermee." << endl;
	}

	bool estOuverte() const {
		return ouverte;
	}
};

class Machine {
protected:
	Etat etat;
	string nom;
	int compteur;

public:
	Machine(const string& nomMachine)
		: etat(Etat::Attente), nom(nomMachine), compteur(0) {}

	virtual ~Machine() = default;

	virtual void cycle() = 0;

	int getCompteur() const {
		return compteur;
	}

	const string& getNom() const {
		return nom;
	}
};

class Remplissage : public Machine {
private:
	Capteur capteur;
	Vanne vanne;

public:
	Remplissage() : Machine("Remplissage") {}

	void cycle() override {
		const bool bouteilleDetectee = capteur.detecter();

		if (bouteilleDetectee) {
			etat = Etat::Remplissage;
		} else {
			etat = Etat::Attente;
		}

		switch (etat) {
			case Etat::Attente:
				cout << "Etat: Attente (aucune bouteille)." << endl;
				break;

			case Etat::Remplissage:
				cout << "Etat: Remplissage." << endl;
				vanne.ouvrir();
				this_thread::sleep_for(chrono::seconds(2));
				vanne.fermer();
				compteur++;
				etat = Etat::Fin;
				cout << "Etat: Fin du remplissage." << endl;
				break;

			case Etat::Fin:
				cout << "Etat: Fin." << endl;
				break;

			case Etat::Defaut:
				cout << "Etat: Defaut machine." << endl;
				break;
		}
	}
};


class Etiquetage : public Machine {
public:
	Etiquetage() : Machine("Etiquetage") {}

	void cycle() override {
		etat = Etat::Attente;

		if (etat == Etat::Attente) {
			cout << "Etat: Attente (preparation etiquetage)." << endl;
			cout << "Etiquetage en cours..." << endl;
			this_thread::sleep_for(chrono::seconds(1));
			compteur++;
			etat = Etat::Fin;
			cout << "Etat: Fin etiquetage." << endl;
			return;
		}

		if (etat == Etat::Defaut) {
			cout << "Etat: Defaut machine." << endl;
		}
	}
};

int main() {
	Remplissage remplissage;
	Etiquetage etiquetage;
	vector<Machine*> machines = {&remplissage, &etiquetage};

	int cycles;
	cout << "Nombre de cycles usine : ";
	cin >> cycles;

	for (int i = 1; i <= cycles; i++) {
		cout << "\nCycle " << i << endl;
		for (Machine* machine : machines) {
			cout << "--- Machine: " << machine->getNom() << " ---" << endl;
			machine->cycle();
		}
	}

	cout << "\nNombre total de remplissages effectues : "
			 << remplissage.getCompteur() << endl;
	cout << "Nombre total d'etiquetages effectues : "
			 << etiquetage.getCompteur() << endl;

	return 0;
}