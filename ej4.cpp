#include <iostream>
#include <queue>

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

// Determina si el árbol está completo
bool esCompleto(Nodo<int>* raiz) {

    if (raiz == nullptr)
        return true;

    queue<Nodo<int>*> cola;
    cola.push(raiz);

    bool encontradoNull = false;

    while (!cola.empty()) {

        Nodo<int>* nodo = cola.front();
        cola.pop();

        if (nodo == nullptr) {
            encontradoNull = true;
        }
        else {
            if (encontradoNull)
                return false;

            cola.push(nodo->left);
            cola.push(nodo->right);
        }
    }

    return true;
}

// Cálcula en ancho máximo
int anchoMaximo(Nodo<int>* raiz) {

    if (raiz == nullptr)
        return 0;

    queue<Nodo<int>*> cola;
    cola.push(raiz);

    int maxAncho = 0;

    while (!cola.empty()) {

        int tamañoNivel = cola.size();

        if (tamañoNivel > maxAncho)
            maxAncho = tamañoNivel;

        for (int i = 0; i < tamañoNivel; i++) {

            Nodo<int>* nodo = cola.front();
            cola.pop();

            if (nodo->left != nullptr)
                cola.push(nodo->left);

            if (nodo->right != nullptr)
                cola.push(nodo->right);
        }
    }
    return maxAncho;
}

// Y determina la profundidad máxima
int profundidadMinima(Nodo<int>* raiz) {

    if (raiz == nullptr)
        return 0;

    queue<pair<Nodo<int>*, int>> cola;
    cola.push(make_pair(raiz, 1));

    while (!cola.empty()) {

        pair<Nodo<int>*, int> actual = cola.front();
        cola.pop();

        Nodo<int>* nodo = actual.first;
        int nivel = actual.second;

        if (nodo->left == nullptr && nodo->right == nullptr)
            return nivel;

        if (nodo->left != nullptr)
            cola.push(make_pair(nodo->left, nivel + 1));

        if (nodo->right != nullptr)
            cola.push(make_pair(nodo->right, nivel + 1));
    }
    return 0;
}

int main() {

    // Se utilizan valores al azar
    Nodo<int>* raiz = new Nodo<int>(1);
    raiz->left = new Nodo<int>(2);
    raiz->right = new Nodo<int>(3);
    raiz->left->left = new Nodo<int>(4);
    raiz->left->right = new Nodo<int>(5);
    raiz->right->left = new Nodo<int>(6);

    // Se calculan y determinan lo solicitado
    cout << "Es completo: " << esCompleto(raiz) << endl;
    cout << "Ancho maximo: " << anchoMaximo(raiz) << endl;
    cout << "Profundidad minima: " << profundidadMinima(raiz) << endl;

    return 0;
}