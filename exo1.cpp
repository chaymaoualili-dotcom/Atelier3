#include <iostream>
using namespace std;

const int MAX = 100; // taille maximale de la pile

class Pile {
private:
    int elements[MAX]; // tableau pour stocker les éléments
    int sommet;        // indice du sommet (-1 = pile vide)

public:
    // Constructeur : pile vide
    Pile() {
        sommet = -1;
    }

    // Empiler un élément
    void push(int x) {
        if (sommet >= MAX - 1) {
            cout << "Erreur : la pile est pleine !" << endl;
        } else {
            sommet++;
            elements[sommet] = x;
        }
    }

    // Dépiler un élément
    int pop() {
        if (sommet < 0) {
            cout << "Erreur : la pile est vide !" << endl;
            return -1;
        } else {
            int val = elements[sommet];
            sommet--;
            return val;
        }
    }

    // Vérifie si la pile est vide
    bool estVide() {
        return (sommet < 0);
    }
};

int main() {
    Pile p1, p2;

    cout << "Empilage dans p1 : 10, 20, 30" << endl;
    p1.push(10);
    p1.push(20);
    p1.push(30);

    cout << "Empilage dans p2 : 5, 15" << endl;
    p2.push(5);
    p2.push(15);

    cout << "\nDepilage p1 : ";
    while (!p1.estVide()) {
        cout << p1.pop() << " ";
    }

    cout << "\nDepilage p2 : ";
    while (!p2.estVide()) {
        cout << p2.pop() << " ";
    }

    cout << endl;
    return 0;
}
