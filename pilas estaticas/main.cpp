// main.cpp
#include <iostream>
#define TAM 50

// ---------------- CLASE EMPLEADO ----------------
class Empleado {
private:
    int id;
    float salario;
public:
    Empleado() : id(0), salario(0.0f) {}
    Empleado(int i, float s) : id(i), salario(s) {}

    void mostrar() const {
        std::cout << "ID: " << id << " | Salario: $" << salario << std::endl;
    }

    void capturar() {
        std::cout << "Ingrese ID: ";
        std::cin >> id;
        std::cout << "Ingrese salario: ";
        std::cin >> salario;
    }
};

// ---------------- CLASE LISTA
class Lista {
private:
    Empleado datos[TAM];
    int ult; // índice del último elemento; -1 cuando está vacía
public:
    Lista() : ult(-1) {}

    bool vacia() const { return ult == -1; }
    bool llena() const { return ult == TAM - 1; }

    // inserta elem en la posición pos (0..ult+1)
    bool inserta(const Empleado& elem, int pos) {
        if (llena() || pos < 0 || pos > ult + 1) {
            std::cout << "\n No se pudo insertar";
            return false;
        }
        int i = ult + 1;
        while (i > pos) {
            datos[i] = datos[i - 1];
            --i;
        }
        datos[pos] = elem;
        ++ult;
        return true;
    }

    // elimina en la posición pos (0..ult)
    bool elimina(int pos) {
        if (vacia() || pos < 0 || pos > ult) {
            std::cout << "\n No se pudo eliminar";
            return false;
        }
        int i = pos;
        while (i < ult) {
            datos[i] = datos[i + 1];
            ++i;
        }
        --ult;
        return true;
    }

    // recupera elemento en la posición pos (0..ult)
    Empleado recupera(int pos) const {
        if (vacia() || pos < 0 || pos > ult) {
            std::cout << "\n Insuficiencia de datos";
            return Empleado();
        }
        return datos[pos];
    }

    int primero() const { return vacia() ? -1 : 0; }
    int ultimo()  const { return vacia() ? -1 : ult; }
};

// ---------------- CLASE PILA
class Pila {
private:
    Lista L; // reutilizamos Lista
public:
    bool vacia() const { return L.vacia(); }
    bool llena() const { return L.llena(); }

    bool push(const Empleado& e) {
        int pos = L.vacia() ? 0 : L.ultimo() + 1; // insertar al final (cima)
        return L.inserta(e, pos);
    }

    bool pop() {
        if (L.vacia()) {
            std::cout << "\nLa pila esta vacia\n";
            return false;
        }
        return L.elimina(L.ultimo()); // eliminar del final (cima)
    }

    Empleado top() const {
        if (L.vacia()) {
            std::cout << "\nLa pila esta vacia\n";
            return Empleado();
        }
        return L.recupera(L.ultimo()); // leer el final (cima)
    }
};

// ---------------- MAIN ----------------
int main() {
    Pila mipila;
    int opcion;

    do {
        std::cout << "1. Push\n";
        std::cout << "2. Pop\n";
        std::cout << "3. Top\n";
        std::cout << "4. Salir\n";
        std::cout << "Elige una opcion: ";
        std::cin >> opcion;

        switch (opcion) {
        case 1: {
            Empleado e;
            e.capturar();
            mipila.push(e);
            break;
        }
        case 2:
            mipila.pop();
            break;
        case 3: {
            Empleado e = mipila.top();
            if (!mipila.vacia()) {
                std::cout << "Empleado en la cima:\n";
                e.mostrar();
            }
            break;
        }
        case 4:
            std::cout << "\nSaliendo del programa...\n";
            break;
        default:
            std::cout << "\nOpcion invalida\n";
        }
    } while (opcion != 4);

    return 0;
}
