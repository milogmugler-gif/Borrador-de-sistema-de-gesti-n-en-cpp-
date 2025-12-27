#include <iostream>
#include "ArchivoPedido.h"


using namespace std;
///4-12   agrego estas funciones para mostrar en pedido los datos del cliente  detallePedido.mostrar()



bool obtenerClientePorID(int id, Cliente &out) {
    FILE *p = fopen("Clientes.dat", "rb");
    if (p == nullptr) return false;

    Cliente aux;
    while (fread(&aux, sizeof(Cliente), 1, p) == 1) {
        if (aux.getIDcliente() == id) {
            out = aux;
            fclose(p);
            return true;
        }
    }

    fclose(p);
    return false;
}

///esta funcion la uso para mostrar el pedido haciendo referencia al producto
bool obtenerProductoPorId(int id, Producto &prod){
      FILE *p = fopen("Stok.dat", "rb");
    if (p == nullptr) return false;

    Producto aux;
    while (fread(&aux, sizeof(Cliente), 1, p) == 1) {
        if (aux.getIdProducto() == id) {
            prod = aux;
            fclose(p);
            return true;
        }
    }

    fclose(p);
    return false;

}




///         CARGAR PEDIDO       ///

bool CargarPedido(DetallePedido obj){
FILE *pPedido;

pPedido=fopen("Pedidos.dat","ab");
if(pPedido==nullptr) return false;
bool escribo2=fwrite(&obj,sizeof(DetallePedido),1,pPedido);

fclose(pPedido);
return escribo2;
}
///        MOSTRAR PEDIDO       ///

bool mostrarRegistroPedido(){
    DetallePedido obj;
    FILE *pPedido;
    pPedido=fopen("Pedidos.dat","rb");
    if(pPedido==nullptr) return false;
    while(fread(&obj,sizeof(DetallePedido),1,pPedido)==1){
        obj.Mostrar();
        cout<<endl<<endl;
    }
    fclose(pPedido);
    return true;
}




///     FUNCIONES SECUNDARIAS       ///



int cantPedidos()
{
    FILE *pPedido = fopen("Pedidos.dat", "rb");
    if(pPedido == nullptr)
    {
        return 0;
    }
    fseek(pPedido, 0, SEEK_END);
    int cantidadRegistros = ftell(pPedido) / sizeof(DetallePedido);
    fclose(pPedido);
    return cantidadRegistros;
}


bool buscarPorIdPedido()
{
    DetallePedido reg;
    FILE *pPedido = fopen("Pedidos.dat","rb");
    if(pPedido==nullptr)
    {
        cout << "No hay pedidos registrados." << endl;
        return false;
    }

    int cantidadRegistros = cantPedidos();
    int idPedido = pedirNumero("INGRESAR EL ID DEL PEDIDO A BUSCAR: ");
    bool encontrado = false;

    rewind(pPedido);                                            ////????????
    for (int i = 0; i < cantidadRegistros; ++i)
    {
        if (fread(&reg, sizeof(DetallePedido), 1, pPedido) != 1) break; ///por q break
        if (reg.getIdPedido() == idPedido)
        {
            cout<<endl<<"--------------------------------------"<<endl;
            reg.Mostrar();
            cout<<endl<<"--------------------------------------"<<endl;
            encontrado = true;
            break;
        }
    }

    fclose(pPedido);

    if (!encontrado)
    {
        cout << " El ID " << idPedido << " no se encuentra en los pedidos." << endl;
    }

    return encontrado;
}
