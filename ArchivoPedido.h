#ifndef ARCHIVOPEDIDO_H_INCLUDED
#define ARCHIVOPEDIDO_H_INCLUDED
#include "clsCliente.h"
#include "clsDetallePedido.h"
#include "clsProducto.h"
#include "verificaciones.h"

///4-12   agrego estas funciones para mostrar en pedido los datos del cliente  detallePedido.mostrar()

bool obtenerClientePorID(int id, Cliente &aux);

bool obtenerProductoPorId(int id, Producto &prod);

///         CARGAR PEDIDO       ///

bool CargarPedido(DetallePedido obj);
///        MOSTRAR PEDIDO       ///

bool mostrarRegistroPedido();




///     FUNCIONES SECUNDARIAS       ///



int cantPedidos();

bool buscarPorIdPedido();


#endif // ARCHIVOPEDIDO_H_INCLUDED
