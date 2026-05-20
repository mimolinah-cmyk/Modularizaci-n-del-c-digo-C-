#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Estructura del producto
struct Producto {
    string codigo;
    string nombre;
    int cantidad;
};

// Mostrar menú
void mostrarMenu() {

    cout << "\n===== SISTEMA DE INVENTARIO =====\n";
    cout << "1. Agregar producto\n";
    cout << "2. Listar productos\n";
    cout << "3. Actualizar cantidad\n";
    cout << "4. Reporte de bajo inventario\n";
    cout << "5. Salir\n";
    cout << "Seleccione una opcion: ";
}

// Buscar producto
int buscarProducto(vector<Producto>& inventario, string codigo) {

    for (int i = 0; i < inventario.size(); i++) {

        if (inventario[i].codigo == codigo) {

            return i;
        }
    }

    return -1;
}

// Agregar producto
void agregarProducto(vector<Producto>& inventario) {

    Producto nuevo;

    cout << "\nCodigo del producto: ";
    cin >> nuevo.codigo;

    // Validar duplicados
    if (buscarProducto(inventario, nuevo.codigo) != -1) {

        cout << "El producto ya existe.\n";
        return;
    }

    cin.ignore();

    cout << "Nombre del producto: ";
    getline(cin, nuevo.nombre);

    cout << "Cantidad: ";
    cin >> nuevo.cantidad;

    inventario.push_back(nuevo);

    cout << "Producto agregado correctamente.\n";
}

// Listar productos
void listarProductos(vector<Producto>& inventario) {

    if (inventario.empty()) {

        cout << "\nNo hay productos registrados.\n";
        return;
    }

    cout << "\n===== INVENTARIO =====\n";

    for (int i = 0; i < inventario.size(); i++) {

        cout << "Codigo: " << inventario[i].codigo << endl;
        cout << "Nombre: " << inventario[i].nombre << endl;
        cout << "Cantidad: " << inventario[i].cantidad << endl;
        cout << "-------------------------\n";
    }
}

// Actualizar cantidad
void actualizarCantidad(vector<Producto>& inventario) {

    string codigo;
    int nuevaCantidad;

    cout << "\nIngrese el codigo del producto: ";
    cin >> codigo;

    int posicion = buscarProducto(inventario, codigo);

    if (posicion == -1) {

        cout << "Producto no encontrado.\n";
        return;
    }

    cout << "Nueva cantidad: ";
    cin >> nuevaCantidad;

    inventario[posicion].cantidad = nuevaCantidad;

    cout << "Cantidad actualizada correctamente.\n";
}

// Reporte bajo inventario
void reporteBajoInventario(vector<Producto>& inventario) {

    int limite;

    cout << "\nIngrese el limite minimo: ";
    cin >> limite;

    cout << "\n===== PRODUCTOS CON BAJO INVENTARIO =====\n";

    bool encontrado = false;

    for (int i = 0; i < inventario.size(); i++) {

        if (inventario[i].cantidad < limite) {

            cout << "Codigo: " << inventario[i].codigo << endl;
            cout << "Nombre: " << inventario[i].nombre << endl;
            cout << "Cantidad: " << inventario[i].cantidad << endl;
            cout << "-------------------------\n";

            encontrado = true;
        }
    }

    if (!encontrado) {

        cout << "No hay productos con bajo inventario.\n";
    }
}

// Programa principal
int main() {

    vector<Producto> inventario;

    int opcion;

    do {

        mostrarMenu();
        cin >> opcion;

        switch (opcion) {

            case 1:
                agregarProducto(inventario);
                break;

            case 2:
                listarProductos(inventario);
                break;

            case 3:
                actualizarCantidad(inventario);
                break;

            case 4:
                reporteBajoInventario(inventario);
                break;

            case 5:
                cout << "Saliendo del sistema...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
        }

    } while (opcion != 5);

    return 0;
}