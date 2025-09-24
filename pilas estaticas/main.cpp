#include <iostream>
#define TAM 50

// ---------------- CLASE EMPLEADO ----------------
class Empleado {
private:
    int id;
    float salario;
public:
    Empleado() : id(0), salario(0.0) {}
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

// CLASE PILA
class Pila {
private:
    Empleado datos[TAM];
    int ult;
public:
    Pila() : ult(-1) {}

    bool vacia() const { return ult == -1; }
    bool llena() const { return ult == TAM - 1; }

    bool push(const Empleado& e) {
        if (llena()) {
            std::cout << "\nLa pila esta llena\n";
            return false;
        }
        datos[++ult] = e;
        return true;
    }

    bool pop() {
        if (vacia()) {
            std::cout << "\nLa pila esta vacia\n";
            return false;
        }
        ult--;
        return true;
    }

    Empleado top() const {
        if (vacia()) {
            std::cout << "\nLa pila esta vacia\n";
            return Empleado();
        }
        return datos[ult];
    }
};

// main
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
