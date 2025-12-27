#ifndef ARCHIVOCLIENTES_H_INCLUDED
#define ARCHIVOCLIENTES_H_INCLUDED
#include "clsCliente.h"


bool cargarRegistroCliente(Cliente reg);
bool mostrarRegistroCliente();

bool mostrarClienteEliminados();

bool recuperarClientePorID(int idBuscado);
int cantClientes();

int cantClientesActivos();

int getNewId();
bool buscarPorId(int idBuscar);
bool eliminarClientePorID(int idBuscado);

bool existenClientesEliminados();



#endif // ARCHIVOCLIENTES_H_INCLUDED
