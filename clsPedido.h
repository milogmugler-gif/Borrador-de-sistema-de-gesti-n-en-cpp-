#ifndef CLSPEDIDO_H_INCLUDED
#define CLSPEDIDO_H_INCLUDED
#include "clsFecha.h"

class Pedido {
protected:
    int idPedido;
    int idCliente;
    Fecha fechaPedido;
    float total;
    bool estado;

public:
    // Constructor
   // Pedido();

    // Setters
    void setIdCliente(int);
    void setIdPedido(int);
    void setFechaPedido(Fecha fechaPedido);
    void setTotal(float);
    void setEstado(bool);

    // Getters
    int getIdCliente();
    int getIdPedido();
    Fecha getFechaPedido();
    float getTotal();
    bool getEstado();

    void Mostrar();
    bool cargar();
};

#endif // CLSPEDIDO_H_INCLUDED
