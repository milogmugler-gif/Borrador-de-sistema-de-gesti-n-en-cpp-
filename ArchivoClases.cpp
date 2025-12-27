/*
#include <iostream>
#include <cstring>
#include <cstdlib>
#include "verificaciones.h"
#include "clsCliente.h"
#include "clsProducto.h"
#include "clsDetallePedido.h"
#include "Submenus.h"
#include "cargarCadena.h"
#include "clsPedido.h"
#include "ArchivoClases.h"
ArchivoClientes::ArchivoCliente(std::string nombreArchivo){
    _nombreArchivo = nombreArchivo;
}

bool ArchivoClientes::Guardar(Cliente clientes){
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "ab");
    if(pArchivo == NULL){
        return false;
    }
    bool ok = fwrite(&clientes, sizeof(Cliente), 1, pArchivo);
    fclose(pArchivo);
    return ok;
}


Cliente ArchivoClientes::Leer(int posicion){
    Cliente clientes;
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "rb");
    if(pArchivo == NULL){
        return clientes;
    }
    fseek(pArchivo, sizeof(Cliente) * posicion, SEEK_SET);
    fread(&clientes, sizeof(Cliente), 1, pArchivo);
    fclose(pArchivo);
    return clientes;
}
/*
int ArchivoClientes::CantidadRegistros(){
    FILE *pArchivo = fopen(_nombreArchivo.c_str(), "rb");
    if(pArchivo == NULL){
        return 0;
    }
    fseek(pArchivo, 0, SEEK_END);
    int cantidadRegistros = ftell(pArchivo) / sizeof(Cliente);
    fclose(pArchivo);
    return cantidadRegistros;
}
*/

