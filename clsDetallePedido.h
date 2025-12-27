#ifndef CLSDETALLEPEDIDO_H_INCLUDED
#define CLSDETALLEPEDIDO_H_INCLUDED
#include "clsFecha.h"
#include "clsCliente.h"
class DetallePedido {
private:
    int idDetalle;
    int idPedido;
    int idProducto;
    int idCliente;
    int cantidad;
    float precioUnitario;
    int metodoPago;
    float Subtotal;
    Fecha fechaPedido;
    int CantidadDiferenteProductos;

public:
    // Constructor
    DetallePedido();

    // Setters
    void setIdDetalle(int);
    void setIdPedido(int);
    void setIdProducto(int);
    void setIdCliente(int);
    void setCantidad(int);
    void setPrecioUnitario(float);
    void setMetodoPago(int);
    void setSubtotal(float);
    void setCantidadDiferenteProductos(int);

    // Getters

    int getIdPedido();
    int getIdProducto();
    int getIdDetalle();
    int getIdCliente();
    int getCantidad();
    float getPrecioUnitario();
    int getMetodoPago();
    float getSubtotal();
    int getCantidadDiferenteProductos();

    void Mostrar();
    void Cargar();
    int vecCantProductos[30]{}; ///para todos los id de productos
    int vecIdProductos[30]{};
    float vecPrecioUnitario[30]{};
    int cantidadProductos();
};


#endif // CLSDETALLEPEDIDO_H_INCLUDED
