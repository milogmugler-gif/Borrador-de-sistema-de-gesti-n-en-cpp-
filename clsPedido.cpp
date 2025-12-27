#include <iostream>
#include "clsPedido.h"
#include "clsFecha.h"
#include "clsCliente.h"
#include "clsDetallePedido.h"
using namespace std;

// Setters
    void Pedido::setIdCliente(int id){
        idCliente = id;
    }
    void Pedido::setIdPedido(int idpedido){
        idPedido = idpedido;
    }
    void Pedido::setFechaPedido(Fecha fPedido){
       fechaPedido = fPedido;
    }
    void Pedido::setTotal(float tot){
        total = tot;
    }
    void Pedido::setEstado(bool estad){
        estado = estad;

    }

    // Getters
    int Pedido::getIdCliente(){return idCliente;}
    int Pedido::getIdPedido(){return idPedido;}
    Fecha Pedido::getFechaPedido(){return fechaPedido;}
    float Pedido::getTotal(){return total;}
    bool Pedido::getEstado(){return estado;}


    void Pedido::Mostrar(){
    cout << "NRO CLIENTE: " << idCliente << endl;
    cout << "FECHA PEDIDO: ";
    fechaPedido.mostrar();
    cout << "Total: $" << total << endl;
    cout << "Estado: " << (estado ? "Activo" : "Cerrado") << endl;
}


    bool Pedido::cargar(){
        Fecha aux;
        Pedido reg;
        cout<<"N� CLIENTE: ";
         cin>>idCliente;
        cout<<"FECHA PEDIDO: ";
        aux.cargar();

    }
    /// copie el metodo de cliente

int getNewIdPedido() {                    ///para que no se repita el id, busco el ultimo y le sumo 1
    FILE *pPedido = fopen("pedidos.dat", "rb");
    if (pPedido == nullptr) return 1;

    DetallePedido reg;
    int maxID = 0;

    while (fread(&reg, sizeof(DetallePedido), 1, pPedido) == 1) {
        if (reg.getIdPedido()> maxID) {
            maxID = reg.getIdPedido();
        }
    }

    fclose(pPedido);
    return maxID + 1;
}
