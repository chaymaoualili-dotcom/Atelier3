#include<iostream>
#include<string>
using namespace std;

// classe client

class client{
private:
    int id;
    string nom;
    string prenom;

public:
    client(){
        id=0;
        nom="Inconnu";
        prenom="Inconnu";
    }

    client(int a,string b,string c){
        id=a;
        nom=b;
        prenom=c;
    }

    client(const client &autre){
        id = autre.id;
        nom = autre.nom;
        prenom = autre.prenom;
    }

    ~client(){
        cout<<"destructeur appele pour le client:"<<nom<<endl;
    }

    void afficher() const{
        cout<<id<<","<<nom<<","<<prenom<<endl;
    }
};

//classe compte

class compte{
public:
    int numero;
    float solde;
    client* clientAssocie; // pointeur vers client
    static int compteur;

    // Constructeur sans paramètre
    compte(){
        clientAssocie = nullptr;
        compteur++;
    }

    // Constructeur avec paramètres 
    compte(int a,float b,int idClient,string nomClient,string prenomClient){
        numero = a;
        solde = b;
        clientAssocie = new client(idClient,nomClient,prenomClient); // allocation dynamique
        compteur++;
    }

/*ATTENTION : il faut utiliser une copie profonde , car lorsqu'on copie un objet 
  qui contient un pointeur la copie superficielle copie seulement l’adresse pas 
  l’objet pointé . cependant , On alloue un nouveau client et on copie les valeurs
   du client existant si on utilise copie profonde */

    // Constructeur par copie profonde
    compte(const compte &autre){
        numero = autre.numero;
        solde = autre.solde;
        if(autre.clientAssocie != nullptr)
            clientAssocie = new client(*autre.clientAssocie); // copie dynamique
        else
            clientAssocie = nullptr;
        compteur++;
    }


/*le destructeur est indispensable pour libérer la mémoire du client associé*/

    // Destructeur
    ~compte(){
        delete clientAssocie; // libération mémoire
        cout<<"memoire de client associe liberee pour le compte numero "<<numero<<endl;
        compteur--;
    }

    // Méthode statique pour afficher le nombre total de comptes existants
    static void afficher(){
        cout << "Nombre total de comptes existants : " << compteur << endl;
    }
};

int compte::compteur = 0;

/*On déclare la fonction inline car elle est très courte (une seule instruction).
Cela évite le coût d’un appel de fonction et rend le code plus efficace*/

//Fonction utilitaire pour calculer les intérêts
inline float calculInteret(float solde, float taux) {
    return solde + (solde * taux / 100);
}

int main(){
    compte compte1; // compte vide
    compte compte2(1234567890,50000,1010,"Oualili","Chayma"); // client alloue dynamiquement
    compte compte3(compte2); // copie profonde

    // Afficher les clients associés 
    cout << "Clients associes aux comptes :" << endl;
    if (compte1.clientAssocie != nullptr) {
        cout << "Compte1 -> ";
        compte1.clientAssocie->afficher();
    } else {
        cout << "Compte1 -> Aucun client associe" << endl;
    }

    if (compte2.clientAssocie != nullptr) {
        cout << "Compte2 -> ";
        compte2.clientAssocie->afficher();
    } else {
        cout << "Compte2 -> Aucun client associe" << endl;
    }

    if (compte3.clientAssocie != nullptr) {
        cout << "Compte3 -> ";
        compte3.clientAssocie->afficher();
    } else {
        cout << "Compte3 -> Aucun client associe" << endl;
    }

    //Exemple d’utilisation de la fonction calculInteret
    float nouveauSolde = calculInteret(compte2.solde, 5.0); //taux de 5% 
    cout << "\n Solde du compte2 apres application d'un taux de 5% : " << nouveauSolde << endl;

    // Appel de la methode statique de la classe compte
    compte::afficher();

    return 0;
}

/*                   QUESTION DE REFLEXION

1/. Copie superficielle : copie seulement le pointeur (les deux objets partagent la même zone mémoire).
    Copie profonde : crée un nouvel objet indépendant avec sa propre copie des données.

2/. Le compteur doit être statique pour être partagé par tous les objets et compter le total global des comptes.

3/. Une méthode statique appartient à la classe, pas à un objet ; une méthode normale agit sur un objet précis.

4/. Une fonction est inline quand elle est courte et appelée souvent, pour éviter le coût d’un appel de fonction.

5/. Si on oublie de libérer la mémoire, on provoque une fuite mémoire (la mémoire reste occupée inutilement).    */
