#include <iostream>
#include <stack>

using namespace std;

template<typename T>
struct Nodo {
    T x;
    Nodo<T>* left;
    Nodo<T>* right;

    Nodo(T dato) {
        x = dato;
        left = nullptr;
        right = nullptr;
    }
};

bool existeCaminoSuma(Nodo<int>* raiz, int K) {

    if (raiz == nullptr)
        return false;

    stack<pair<Nodo<int>*, int>> pila;
    pila.push(make_pair(raiz, raiz->x));

    while (!pila.empty()) {

        pair<Nodo<int>*, int> actual = pila.top();
        pila.pop();

        Nodo<int>* nodo = actual.first;
        int suma = actual.second;

        // Si es hoja y la suma coincide
        if (nodo->left == nullptr && nodo->right == nullptr && suma == K)
            return true;

        if (nodo->right != nullptr)
            pila.push(make_pair(nodo->right, suma + nodo->right->x));

        if (nodo->left != nullptr)
            pila.push(make_pair(nodo->left, suma + nodo->left->x));
    }

    return false;
}

int main() {

    // Se construye el arbol
    Nodo<int>* raiz = new Nodo<int>(5);
    raiz->left = new Nodo<int>(4);
    raiz->right = new Nodo<int>(8);
    raiz->left->left = new Nodo<int>(11);
    raiz->left->left->left = new Nodo<int>(7);
    raiz->left->left->right = new Nodo<int>(2);
    raiz->right->left = new Nodo<int>(13);
    raiz->right->right = new Nodo<int>(4);
    raiz->right->right->right = new Nodo<int>(1);

    // Cuidado al ejecutar, puede demorar e incluso trabarse
    int K = 16;

    if (existeCaminoSuma(raiz, K))
        cout << "Existe camino con suma de K: " << K << endl;
    else
        cout << "No existe camino con suma de K: " << K << endl;

    return 0;
}