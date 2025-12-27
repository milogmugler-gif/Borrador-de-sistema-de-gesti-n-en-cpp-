#ifndef SUBMENUS_H_INCLUDED
#define SUBMENUS_H_INCLUDED
bool subMenuCliente();
int menuPrincipal();
bool subMenuStock();
void subMenuPedidos();
bool Estadisticas();


///int menuPrincipal();
bool CargarPedido(DetallePedido obj);
bool mostrarRegistroPedido();
bool eliminarClientePorID(int idBuscado);
///bool subMenuCliente();
///bool subMenuStock();
                 ////egregue el id auto incrementable


///void subMenuPedidos();
int cantPedidos();
bool buscarPorIdPedido();
bool cambiarStock();
bool Estadisticas();

int getNewIdPedido();



#endif // SUBMENUS_H_INCLUDED
