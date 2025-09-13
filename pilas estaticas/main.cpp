#include <iostream>
#include <string>
#define TAM 50

// Clase Empleado
class Empleado {
private:
    std::string nombre;
    int id;
public:
    Empleado() : nombre(""), id(0) {}
    Empleado(std::string nom, int i) : nombre(nom), id(i) {}
    
    void mostrar() const {
        std::cout << "ID: " << id << ", Nombre: " << nombre << std::endl;
    }
};

// Clase Pila
class Pila {
private:
    Empleado datos[TAM];
    int tope;
public:
    Pila() : tope(-1) {}
    
    bool vacia() const {
        return tope == -1;
    }

    bool llena() const {
        return tope == TAM - 1;
    }

    bool push(const Empleado& emp) {
        if (llena()) {
            std::cout << "Pila llena, no se puede insertar.\n";
            return false;
        }
        datos[++tope] = emp;
        return true;
    }

    bool pop() {
        if (vacia()) {
            std::cout << "Pila vacía, no se puede eliminar.\n";
            return false;
        }
        tope--;
        return true;
    }

    Empleado top() const {
        if (vacia()) {
            std::cout << "Pila vacía.\n";
            return Empleado(); // Devuelve un objeto vacío
        }
        return datos[tope];
    }
};

// Función principal con menú
int main() {
    Pila pila;
    int opcion;
    std::string nombre;
    int id;

    do {
        std::cout << "\n--- MENU ---\n";
        std::cout << "1. Push\n";
        std::cout << "2. Pop\n";
        std::cout << "3. Top\n";
        std::cout << "4. Salir\n";
        std::cout << "Opción: ";
        std::cin >> opcion;

        switch (opcion) {
        case 1:
            std::cout << "Ingrese nombre del empleado: ";
            std::cin >> nombre;
            std::cout << "Ingrese ID del empleado: ";
            std::cin >> id;
            pila.push(Empleado(nombre, id));
            break;
        case 2:
            pila.pop();
            break;
        case 3:
            pila.top().mostrar();
            break;
        case 4:
            std::cout << "Saliendo del programa...\n";
            break;
        default:
            std::cout << "Opción inválida.\n";
        }

    } while (opcion != 4);

    return 0;
}
