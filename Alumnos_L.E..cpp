#include <iostream>
#include <string>
#include <limits> // Necesario para limpiar el búfer por completo

using namespace std;

// ALUMNO 
class Alumno {
public:
    string nombres;
    string apellidos;
    string carnet;
    string email;
    string telefono;
    float notas[5];

    // promedio
    float promedio() {
        float suma = 0;
        for (int i = 0; i < 5; i++) {
            suma += notas[i];
        }
        return suma / 5.0; // Usar 5.0 para asegurar división flotante
    }

    // los datos
    void mostrar() {
        cout << "\n========================" << endl;
        cout << "Nombres: " << nombres << endl;
        cout << "Apellidos: " << apellidos << endl;
        cout << "Carnet: " << carnet << endl;
        cout << "Email: " << email << endl;
        cout << "Telefono: " << telefono << endl;

        cout << "Notas: ";
        for (int i = 0; i < 5; i++) {
            cout << notas[i] << " ";
        }

        cout << endl;
        cout << "Promedio: " << promedio() << endl;
    }
};

//Crear los nodos 
class Nodo {
public:
    Alumno alumno;
    Nodo* siguiente;

    Nodo(Alumno a) {
        alumno = a;
        siguiente = NULL;
    }
};

// Lista enlazada 
class ListaEnlazada {
private:
    Nodo* inicio;

public:
    ListaEnlazada() {
        inicio = NULL;
    }

    void agregar(Alumno a) {
        Nodo* nuevo = new Nodo(a);

        // Si la lista está vacía
        if (inicio == NULL) {
            inicio = nuevo;
        } else {
            Nodo* aux = inicio;
            while (aux->siguiente != NULL) {
                aux = aux->siguiente;
            }
            aux->siguiente = nuevo;
        }
    }

    // Mostrar alumnos
    void mostrarLista() {
        Nodo* aux = inicio;
        while (aux != NULL) {
            aux->alumno.mostrar();
            aux = aux->siguiente;
        }
    }

    // memoria dinámica
    ~ListaEnlazada() {
        Nodo* aux;
        while (inicio != NULL) {
            aux = inicio;
            inicio = inicio->siguiente;
            delete aux;
        }
    }
};

int main() {
    ListaEnlazada lista;
    char opcion;
    bool primerIngreso = true; // Control para el flujo de cin.ignore()

    do {
        Alumno alumno;

        // MANEJO DE ERRORES EN BÚFER: Evita que se salte el getline después de leer la opción (s/n)
        if (!primerIngreso) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        primerIngreso = false;

        cout << "\n===== INGRESAR ALUMNO =====" << endl;

        cout << "Nombres: ";
        getline(cin, alumno.nombres);

        cout << "Apellidos: ";
        getline(cin, alumno.apellidos);

        cout << "Carnet: ";
        getline(cin, alumno.carnet);

        cout << "Email: ";
        getline(cin, alumno.email);

        cout << "Telefono: ";
        getline(cin, alumno.telefono);

        // Ingreso de notas con validación de rango Y de tipo de dato
        for (int i = 0; i < 5; i++) {
            do {
                cout << "Ingrese nota " << i + 1 << " (0 - 10): ";
                cin >> alumno.notas[i];

                // MANEJO DE ERRORES: Si el usuario ingresa texto en lugar de un número
                if (cin.fail()) {
                    cin.clear(); // Limpia el estado de falla de cin
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta la entrada incorrecta del búfer
                    cout << "[Error] Entrada invalida. Por favor, ingrese un numero entero o decimal." << endl;
                    continue; // Vuelve a evaluar la condición del do-while sin validar el rango
                }

                // Validación de rango requerido por la tarea
                if (alumno.notas[i] < 0 || alumno.notas[i] > 10) {
                    cout << "Nota invalida. Debe estar entre 0 y 10. Intente nuevamente." << endl;
                }

            } while (alumno.notas[i] < 0 || alumno.notas[i] > 10);
        }

        // lista enlazada
        lista.agregar(alumno);

        cout << "\nDesea agregar otro alumno? (s/n): ";
        cin >> opcion;

    } while (opcion == 's' || opcion == 'S');

    // Mostrar información
    cout << "\n===== LISTA DE ALUMNOS =====" << endl;
    lista.mostrarLista();

    return 0;
}
