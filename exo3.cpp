#include<iostream>
using namespace std;

     
typedef struct Element {
    int valeur;
    struct Element* suivant;
} Element;


class liste{
    private:
        Element *Premier;


    public:
   liste(){ 
       Premier=nullptr;
       
   }

    //methode ajouterDebut : ajout au debut de la liste
    void ajouterDebut(int val){
         Element* nouveau = new Element; // créer un nouvel élément
         nouveau->valeur = val;
         nouveau->suivant = Premier; // le nouveau pointe vers l'ancien premier
         Premier = nouveau; 
    }

    //methode suprimerDebut : suppression au debut de la liste
    void suprimerDebut(){
        if(Premier==nullptr){
            cout<<"rien a suprimer, la liste est vide !"<<endl;
        }
        Element *tmp=Premier; //sauvegarde de l'ancien premier
        Premier=Premier->suivant;
        delete tmp;
    }

    // methode afficher : afficher les element de la liste
    void afficher(){
        if(Premier==nullptr){
         cout<<"rien a afficher , la liste est vide !"<<endl;
        }
        Element* temp = Premier;
        cout << "Liste : ";
        while (temp != nullptr) {
            cout << temp->valeur << " ";
            temp = temp->suivant;
        }
        cout << endl;
    }


    ~liste(){
        while(Premier != nullptr)
         suprimerDebut();
    }
    
    
};
int main(){
    liste myliste;
     
     myliste.ajouterDebut(10);
     myliste.ajouterDebut(20);
     myliste.ajouterDebut(30);
     
     myliste.afficher();
     
     myliste.suprimerDebut();
     
     myliste.afficher();
     
     return 0;
}

 