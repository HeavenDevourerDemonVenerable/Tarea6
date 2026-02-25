#include <iostream>
#include <queue>
#include <map>
#include <set>
#include <stack>
#include <unordered_set>
#include <unordered_map>
#include <vector>

using namespace std;

template<typename T>
struct Nodo {
    T x;
    Nodo<T>* left;
    Nodo<T>* right;
    Nodo<T>* padre;
    Nodo(T dato) {
        x = dato;
        left = nullptr;
        right = nullptr;
        padre = nullptr;
    }
};

template<typename T>
class BST {
    Nodo<T>* raiz;

public:
    BST() { raiz = nullptr; }

    void insertar(T dato) {
        Nodo<T>* nuevo = new Nodo<T>(dato);

        if (raiz == nullptr) {
            raiz = nuevo;
            return;
        }

        Nodo<T>* actual = raiz;
        Nodo<T>* padre = nullptr;

        while (actual != nullptr) {
            padre = actual;
            if (dato < actual->x)
                actual = actual->left;
            else
                actual = actual->right;
        }

        nuevo->padre = padre;
        if (dato < padre->x)
            padre->left = nuevo;
        else
            padre->right = nuevo;
    }

    Nodo<T>* buscar(T dato) {
        Nodo<T>* actual = raiz;
        while (actual != nullptr) {
            if (actual->x == dato)
                return actual;
            if (dato < actual->x)
                actual = actual->left;
            else
                actual = actual->right;
        }
        return nullptr;
    }

    void eliminar(T dato) {
        Nodo<T>* nodo = buscar(dato);
        if (nodo == nullptr) return;


        if (nodo->left == nullptr && nodo->right == nullptr) {
            if (nodo == raiz)
                raiz = nullptr;
            else if (nodo->padre->left == nodo)
                nodo->padre->left = nullptr;
            else
                nodo->padre->right = nullptr;
            delete nodo;
        }

        else if (nodo->left == nullptr || nodo->right == nullptr) {
            Nodo<T>* hijo;
            if (nodo->left != nullptr)
                hijo = nodo->left;
            else
                hijo = nodo->right;

            if (nodo == raiz)
                raiz = hijo;
            else if (nodo->padre->left == nodo)
                nodo->padre->left = hijo;
            else
                nodo->padre->right = hijo;

            hijo->padre = nodo->padre;
            delete nodo;
        }

        else {
            Nodo<T>* sucesor = nodo->right;
            while (sucesor->left != nullptr)
                sucesor = sucesor->left;

            nodo->x = sucesor->x;

            if (sucesor->padre->left == sucesor)
                sucesor->padre->left = sucesor->right;
            else
                sucesor->padre->right = sucesor->right;

            if (sucesor->right != nullptr)
                sucesor->right->padre = sucesor->padre;

            delete sucesor;
        }
    }

    void inOrden() {
        stack<Nodo<T>*> pila;
        Nodo<T>* actual = raiz;

        while (actual != nullptr || !pila.empty()) {
            while (actual != nullptr) {
                pila.push(actual);
                actual = actual->left;
            }
            actual = pila.top();
            pila.pop();
            cout << actual->x << " ";
            actual = actual->right;
        }
        cout << endl;
    }

    int altura() {
        return alturaAux(raiz);
    }

    int alturaAux(Nodo<T>* nodo) {
        if (nodo == nullptr)
            return -1;
        int izq = alturaAux(nodo->left);
        int der = alturaAux(nodo->right);
        return 1 + (izq > der ? izq : der);
    }
};

int main() {
    BST<int> bst;

    // Inserto 20 elementos en el arbol
    for (int i = 1; i <= 20; i++)
        bst.insertar(i);

    // Se eliminan 2 elementos
    bst.eliminar(5);
    bst.eliminar(10);

    bst.inOrden();

    cout << "Altura: " << bst.altura() << endl;
}