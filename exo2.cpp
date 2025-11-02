#include<iostream>
using namespace std;
class fichier{
      private:
           char *P;
           int longueur;

      public:
    fichier(){ //consructeur
        P=nullptr;
        longueur=0;
    }

   // methode creation : allocation d'un certain espace
    void creation(int taille){
        longueur=taille;
        P = new char[longueur]; 
        cout<<"memoire allouée pour"<<longueur<<"octets"<<endl;
    }

  //methode remplit : remplissage arbitraire de la memoire
    void remplit(){
        if(P==nullptr){
            cout<<"memoire non allouée !"<<endl;
        }
        for(int i=0;i<longueur;i++){
            P[i]='A'+ (i%26); //remplissage arbitraire
        }
      cout<<"memoire remplit!"<<endl;
     }

  // methode affiche : affichage du contenue de la memoire
    void affiche(){
        if(P==nullptr){
            cout<<"memoire non allouée"<<endl;
        }
      cout<<"contenue de la memoire:"<<endl;
        for(int i=0;i<longueur;i++){
        cout<<P[i]<<" ";
        }
    }


    ~fichier(){  //destructeur
        delete[] P;
    }
};

int main(){

    fichier *f1=new fichier(); //creation dynamique d'objet f1
 
    f1->creation(70);
    f1->remplit();
    f1->affiche();
    
    delete f1;
    return 0;
     
}