#include <iostream>
using namespace std;

class Complex {
private:
    float re; 
    float im; 

public:
    Complex() {
        re = 0;
        im = 0;
    }

    Complex(float r, float i) {
        re = r;
        im = i;
    }

    void afficher() {
        cout << re;
        if (im >= 0)
            cout << " + " << im << "i" << endl;
        else
            cout << " - " << -im << "i" << endl;
    }

    Complex somme(Complex c) {
        Complex result;
        result.re = re + c.re;
        result.im = im + c.im;
        return result;
    }

    void saisir() {
        cout << "Entrez la partie réelle : ";
        cin >> re;
        cout << "Entrez la partie imaginaire : ";
        cin >> im;
    }
};
int main() {
    Complex c1;
    Complex c2;
    Complex resultat;
    
    cout << "Premier nombre" << endl;
    c1.saisir();

    cout << "\nDeuxième nombre" << endl;
    c2.saisir();

    resultat = c1.somme(c2);

    cout << "\nLa somme est : ";
    resultat.afficher();

    return 0;
}