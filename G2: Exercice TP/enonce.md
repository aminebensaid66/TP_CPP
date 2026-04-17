Nous allons écrire un programme complet de remplissage et étiquetage des bouteilles au sein d’une usine:
1. Créer une classe Capteur contenant une méthode détecter retournant un booléen indiquant qu’une bouteille a été détectée.
2. Définir une enum Etat pour connaître l’état de la machine (Attente, Remplissage, Fin ou Défaut)
3. Créer une classe Vanne pour ouverture et Fermeture des vannes
4. Créer une classe Remplissage qui en fonction de l’état va effectuer une action.
Si remplissage, la vanne devra être ouverte pendant 2 secondes. Ajouter un compteur qui compte le nombre de fois le remplissage a été effectué. 

On veut à présent créer une structure plus flexible : une classe de base Machine générique, et des classes spécialisées comme Remplissage et Etiquetage.
1. On définit une classe de base abstraite Machine qui contenant les parties communes (Etat, nom, compteur et méthode de cycle)
// Méthode virtuelle pure : force les classes filles à définir leur propre cycle 
virtual void cycle() = 0; 
int getCompteur()const { return compteur; }
2. Ajouter une classe Etiquetage: qui simule la pose d'une étiquette (affiche "Étiquetage en cours..." pendant 1 seconde) lorsque l’état de la machine est attente.
3. Dans le main, créer un tableau (ou un vecteur) de pointeurs de type Machine* contenant une machine de chaque type. Faites tourner les machines dans une boucle pour simuler le fonctionnement de l'usine.