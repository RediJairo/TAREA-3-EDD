#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

// --- Equivalente a la clase Persona ---
struct Fecha {
    int anio, mes, dia;
};

class Persona {
private:
    string nombre;
    Fecha fechaNacimiento;

public:
    Persona(string n, Fecha f) : nombre(n), fechaNacimiento(f) {}
    Persona() : nombre(""), fechaNacimiento({0,0,0}) {}

    string toString() {
        return "Persona{nombre=" + nombre + ", fechaNacimiento=" +
               to_string(fechaNacimiento.anio) + "-" +
               to_string(fechaNacimiento.mes) + "-" +
               to_string(fechaNacimiento.dia) + "}";
    }
};

// --- Equivalente a la clase Nodo ---
class Nodo {
public:
    Persona dato;
    Nodo* next;

    Nodo(Persona p) : dato(p), next(nullptr) {}
};

// --- Lista Enlazada Simple Circular ---
class LESCircular {
private:
    Nodo* head;
    Nodo* tail;
    int size;

    void validarIndiceInsercion(int indice) {
        if (indice < 0 || indice > size)
            throw out_of_range("Indice insercion INVALIDO");
    }

    void validarIndiceEliminacion(int indice) {
        if (indice < 0 || indice >= size)
            throw out_of_range("Indice eliminacion INVALIDO");
    }

    Nodo* nodoAnterior(int index) {
        Nodo* actual = head;
        for (int i = 0; i < index - 1; i++)
            actual = actual->next;
        return actual;
    }

public:
    LESCircular() : head(nullptr), tail(nullptr), size(0) {}

    bool isEmpty() { return size == 0; }

    // -------- INSERCIONES --------
    void insertaInicio(Persona x) {
        Nodo* nuevo = new Nodo(x);
        if (isEmpty()) {
            head = tail = nuevo;
            tail->next = head;
        } else {
            nuevo->next = head;
            head = nuevo;
            tail->next = head;
        }
        size++;
    }

    void insertaFinal(Persona x) {
        Nodo* nuevo = new Nodo(x);
        if (isEmpty()) {
            head = tail = nuevo;
            tail->next = head;
        } else {
            nuevo->next = head;
            tail->next = nuevo;
            tail = nuevo;
        }
        size++;
    }

    bool insertaXposicion(Persona x, int indice) {
        validarIndiceInsercion(indice);

        if (indice == 0) {
            insertaInicio(x);
            return true;
        }
        if (indice == size) {
            insertaFinal(x);
            return true;
        }

        Nodo* nuevo = new Nodo(x);
        Nodo* anterior = nodoAnterior(indice);
        nuevo->next = anterior->next;
        anterior->next = nuevo;
        size++;
        return true;
    }

    // -------- ELIMINACIONES --------
    bool eliminaInicio() {
        if (isEmpty())
            throw runtime_error("Lista vacia");

        if (size == 1) {
            delete head;
            head = tail = nullptr;
        } else {
            Nodo* temp = head;
            head = head->next;
            tail->next = head;
            delete temp;
        }
        size--;
        return true;
    }

    bool eliminaFinal() {
        if (isEmpty())
            throw runtime_error("Lista vacia");

        if (size == 1) {
            delete head;
            head = tail = nullptr;
        } else {
            Nodo* actual = head;
            while (actual->next != tail)
                actual = actual->next;

            actual->next = head;
            delete tail;
            tail = actual;
        }
        size--;
        return true;
    }

    bool eliminaXposicion(int indice) {
        validarIndiceEliminacion(indice);

        if (indice == 0)
            return eliminaInicio();

        if (indice == size - 1)
            return eliminaFinal();

        Nodo* anterior = nodoAnterior(indice);
        Nodo* eliminar = anterior->next;
        anterior->next = eliminar->next;
        delete eliminar;
        size--;
        return true;
    }

    // -------- MOSTRAR --------
    string toString() {
        if (isEmpty()) return "[]";

        stringstream ss;
        Nodo* actual = head;
        for (int i = 0; i < size; i++) {
            ss << actual->dato.toString();
            if (i < size - 1) ss << "\n->";
            actual = actual->next;
        }
        return ss.str();
    }
};

// --- MAIN ---
int main() {
    try {
        LESCircular lista;

        // LISTA INICIAL
        lista.insertaInicio(Persona("Javier", {1969, 5, 24}));
        lista.insertaFinal(Persona("Hugo", {1969, 1, 1}));
        lista.insertaFinal(Persona("Paco", {1969, 2, 2}));
        lista.insertaFinal(Persona("Luis", {1969, 3, 3}));

        cout << "LISTA INICIAL:\n";
        cout << lista.toString() << "\n\n";

        // ELIMINAR AL INICIO
        cout << "ELIMINAR AL INICIO:\n";
        lista.eliminaInicio();
        cout << lista.toString() << "\n\n";

        // ELIMINAR AL FINAL
        cout << "ELIMINAR AL FINAL:\n";
        lista.eliminaFinal();
        cout << lista.toString() << "\n\n";

        // ELIMINAR POR POSICION
        cout << "ELIMINAR POR POSICION (indice 1):\n";
        lista.eliminaXposicion(1);
        cout << lista.toString() << endl;

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
