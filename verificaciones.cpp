#include <iostream>
#include <cstring>
#include <cstdlib>
#include "verificaciones.h"
#include "clsCliente.h"
#include "clsProducto.h"

using namespace std;


// ////////////////////////////////////
// FUNCIONES DE VALIDACIÓN NUMERICA
// ////////////////////////////////////


/// Verifica si todos los caracteres son numeros

bool esNumero(const char texto[]) {
    int len = strlen(texto);
    if (len == 0) return false;

    for (int i = 0; i < len; i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    return true;
}

int pedirNumero(const char mensaje[]) {
    char entrada[30];

    while (true) {
        cout << mensaje;
        cin >> entrada;

        if (esNumero(entrada)) {
            return atoi(entrada);
        }
        else {
            cout << "ERROR: ingrese solo numeros. Intente otra vez.\n";
            cin.clear();
        }
    }
}
bool existeIDcliente(int idBuscado) {
    FILE *p = fopen("Clientes.dat", "rb");
    if (p == NULL) return false;

    Cliente aux;

    while (fread(&aux, sizeof(Cliente), 1, p) == 1) {
        if (aux.getIDcliente() == idBuscado) {
            fclose(p);
            return true;
        }
    }

    fclose(p);
    return false;
}

/// verifica el ID Producto

bool existeIDproducto(int idBuscado) {
    FILE *p = fopen("Stock.dat", "rb");
    if (p == nullptr) return false;

    Producto aux;
    bool encontrado = false;
    while (fread(&aux, sizeof(Producto), 1, p) == 1) {
        if (aux.getIdProducto() == idBuscado) {
            encontrado = true;
            break;
        }
    }
    fclose(p);
    return encontrado;
}



















