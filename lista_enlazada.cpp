#include <iostream>

using namespace std;

// 	Aqui creamos el nudo 
struct Nodo {
    int dato;
    Nodo* siguiente;
};
// Aqui hacemos nodos dinamicamente 
int main() {

    Nodo* cabeza = NULL;
    Nodo* ultimo = NULL;

    char opcion;
    int valor;

    cout << "===== LISTA ENLAZADA DINAMICA =====\n";

    do {

        // aqui se crea nuevo nodo
        Nodo* nuevo = new Nodo();

        cout << "\nIngrese un valor entero: ";
        cin >> valor;

        nuevo->dato = valor;
        nuevo->siguiente = NULL;

        // Aqui se realiza la lista esta vacia
        if (cabeza == NULL) {
            cabeza = nuevo;
            ultimo = nuevo;
        }
        else {
            // aquí se Enlaza nuevo nodo
            ultimo->siguiente = nuevo;
            ultimo = nuevo;
        }

        cout << "Desea ingresar otro valor? (S/N): ";
        cin >> opcion;

    } while(opcion == 'S' || opcion == 's');



    //  Aqui se van Mostrar lista
    cout << "\n\nContenido de la lista:\n";

    Nodo* actual = cabeza;

    while(actual != NULL) {

        cout << "[" << actual->dato << " | * ] -> ";

        actual = actual->siguiente;
    }

    cout << "[NULL]\n";



    // Aqui en Liberar memoria
    actual = cabeza;

    while(actual != NULL) {

        Nodo* temp = actual;

        actual = actual->siguiente;

        delete temp;
    }

    cout << "\nMemoria liberada correctamente.\n";

    return 0;
    
}
