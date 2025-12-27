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
#include "ArchivoClientes.h"
using namespace std;


        ///           MENu PRINCIPaL      ///

int menuPrincipal(){
    Cliente reg;
    DetallePedido obj;

    bool ciclo=true;
while(ciclo){
        int opc;
    cout << "==================================\n";
    cout << "      EMPANADITAS EL NEGRO       \n";
    cout<<"=================================="<<endl;
    cout<<"|1|      CLIENTES"                <<endl;
    cout<<"|2|      STOCK"                   <<endl;
    cout<<"|3|      PEDIDOS"                 <<endl;
    cout<<"|4|      ESTADISTICAS"            <<endl;
    cout<<"|0|      SALIR"                   <<endl;
    cout<<"=================================="<<endl;
cin>>opc;
switch(opc){

    case 1:{
        ciclo=false;
        system("cls");
        subMenuCliente();
break;
}
 case 2:{
        ciclo=false;
        system("cls");
        subMenuStock();
    break;
    }
    case 3:{
        ciclo=false;
        system("cls");
        subMenuPedidos();
    break;
    }
     case 4:{

             Estadisticas();
             system("pause");
             system("cls");
    break;}
    case 0:{
        return 0;
    break;
    }

    default:cout<<"DATO NO VALIDO..."<<endl;
    system("pause");
    system("cls");

}

}
return 0;
}

        ///         SUBMENu CLIENTE     ///

bool subMenuCliente( ){
    Cliente reg;

int opcion;
bool ciclo=true;
while(ciclo){
    cout<<"================================"<<endl;
    cout<<"Cantidad de clientes: "<<cantClientesActivos()<<endl;
    cout<<"|1| CARGAR CLIENTES             |"<<endl;
    cout<<"|2| MOSTRAR CLIENTES REGISTRADOS|"<<endl;
    cout<<"|3| ELIMINAR CLIENTES POR ID    |"<<endl;
    cout<<"|4| BUSCAR CLIENTES POR ID      |"<<endl;
    cout<<"|5| MOSTRAR CLIENTES ELIMINADOS |"<<endl;                        //MOSTRAR CLIENTES ELIMINADOS
    cout<<"|6| RECUPERAR CLIENTE ELIMINADO |"<<endl;                        ///recuperar cliente eliminado
    cout<<"|0| VOLVER AL MENU PRINCIPAL    |"<<endl;
    cout<<"================================"<<endl;
        cin>>opcion;
        system("cls");
        switch(opcion)
        {
        case 1:
        {
            reg.Cargar();
            cargarRegistroCliente( reg);

            break;
        }
        case 2:
        {
            mostrarRegistroCliente();
            break;
        }
        case 3:
        {
            int idEliminar = pedirNumero("INGRESAR ID A ELIMINAR: ");

            if (!existeIDcliente(idEliminar))
            {
                cout << " El ID " << idEliminar << " no se encuentra en el programa.\n";
                 system("pause");
                break;
            }

            /// Si el ID existe → eliminar
            bool eliminado = eliminarClientePorID(idEliminar);

            if (eliminado)
            {
                cout<<" Cliente eliminado correctamente.\n";
                system("pause");
            }
            else
            {
                cout << " Ocurrió un error al eliminar el cliente.\n";
            }

            break;
        }


        case 4:{
                int idBuscar = pedirNumero("INGRESAR EL ID DEL CLIENTE A BUSCAR: ");
                buscarPorId(idBuscar);
                system("cls");
                break;
}
//        {
//            int idBuscar = pedirNumero("INGRESAR EL ID DEL CLIENTE A BUSCAR: ");
//
//            if (!existeIDcliente(idBuscar))
//            {
//                cout << "El ID " << idBuscar << " no se encuentra en el programa.\n";
//
//                ///break;
//            }
//
//            /// Si existe → mostrarlo
//            Cliente aux;
//            FILE *p = fopen("Clientes.dat", "rb");
//
//            while (fread(&aux, sizeof(Cliente), 1, p) == 1)
//            {
//                if (aux.getIDcliente() == idBuscar)
//                {
//                    cout << "\n--------------------------------------\n";
//                    aux.Mostrar();
//                    cout << "\n--------------------------------------\n";
//                    break;
//                }
//            }
//
//            fclose(p);
//            system("pause");
//
//            break;
//        }
        case 5:{
              mostrarClienteEliminados();
                break;
        }
        case 6:{
                if (!existenClientesEliminados()){
                    cout << "No hay clientes eliminados para recuperar." << endl;
                    system("pause");
                    break;
                }
                int id;
                cout << "Ingrese el ID del cliente a recuperar: ";
                cin >> id;

                recuperarClientePorID(id);
                 system("pause");
                break;
            }
        case 0:
        {
            ciclo = false;
            menuPrincipal();
            break;
        }
        default:
            cout << "DATO NO VALIDO..." << endl;
            break;
        }
        system("cls");
        system("pause");
    }
    return true;
}

        ///     SUBMENU STOCK       ///


bool subMenuStock()
{
    int opc;
    Producto reg;
    bool ciclo=true;
    while(ciclo)
    {
        cout<<"----------------------------"<<endl;
        cout<<"|1| VER                    |"<<endl;
        cout<<"|2| CARGAR PRODUCTO        |"<<endl;
        cout<<"|3| Modificar stock        |"<<endl;
        cout<<"|4| Eliminar producto      |"<<endl;
        cout<<"|0| MENU PRINCIPAL         |"<<endl;
        cout<<"----------------------------"<<endl;
        cin>>opc;
        switch(opc)
        {
        case 1:
        {
            mostrarStock();

            break;
        }
        case 2:
        {
            reg.Cargar();
            ModificarStock(reg);
            system("pause");
            system("cls");
            break;
        }
        case 3:{

            int id = pedirNumero("INGRESE EL ID DEL PRODUCTO A MODIFICAR: ");
                cambiarStock();
            if (!existeIDproducto(id))
            {
                cout << "El ID " << id << " no se encuentra en el stock.\n";
                system("pause");
                system("cls");
                break;
            }
            system("pause");
            system("cls");
            break;
        }
        case 4:
        {

            int idEliminar = pedirNumero("INGRESE EL ID DEL PRODUCTO A ELIMINAR: ");

            if (!existeIDproducto(idEliminar))
            {
                cout << "El ID " << idEliminar << " no se encuentra en el stock.\n";
                system("pause");
                system("cls");
                break;
            }

            if (eliminarProducto(idEliminar))
            {
                cout << " Producto eliminado correctamente.\n";
            }
            else
            {
                cout << " No se pudo eliminar el producto.\n";
            }

            system("pause");
            system("cls");
            break;
        }
        case 0:
        {
            ciclo =false;
            system("cls");
            menuPrincipal();
        }
        default:
            cout<<"DATO INVALIDO..."<<endl;
            system("pause");

        }
    }

}

        ///     SUBMENu PEDIDOS     ///



void subMenuPedidos()
{
    DetallePedido obj;
    Pedido aux;
    int opcion;
    bool ciclo= true;
    while(ciclo)
    {
        cout<<"---------------------"<<endl;
        cout<<"|1| CARGAR PEDIDO"  <<endl;
        cout<<"|2| MOSTRAR PEDIDO" <<endl;
        cout<<"|3| BUSCAR POR ID"  <<endl;
        cout<<"|0|     SALIR"      <<endl;
        cout<<"---------------------"<<endl;
        cin>>opcion;
        switch(opcion)
        {
            system("cls");
        case 1:
        {

            obj.Cargar();
            CargarPedido(obj);
            system("pause");
            system("cls");
            break;
        }

        case 2:
        {
            mostrarRegistroPedido();

            system("pause");
            system("cls");
            break;
        }
        case 3:
        {
            buscarPorIdPedido();
            system("pause");
            system("cls");
            break;
        }

        case 0:
        {
            ciclo=false;
            system("cls");
            menuPrincipal();
        }
        }
    }
}

bool Estadisticas()
{
    FILE *p = fopen("Pedidos.dat","rb");
    if(p == nullptr)
    {
        cout << "No se pudo abrir Pedidos.dat" << endl;
        return false;
    }


    DetallePedido reg;
    int maxProductoID = 0;
    int maxClienteID = 0;
    bool hayPedidos = false;

    while(fread(&reg, sizeof(DetallePedido), 1, p) == 1)
    {
        hayPedidos = true;
        int idP = reg.getIdProducto();
        int idC = reg.getIdCliente();

        if(idP > maxProductoID) maxProductoID = idP;
        if(idC > maxClienteID)  maxClienteID = idC;
        }



    if(maxProductoID < 1) maxProductoID = 0;
    if(maxClienteID < 1)  maxClienteID = 0;


    long long *ventasProducto = nullptr;
    int *pedidosCliente = nullptr;
    double *recaudoCliente = nullptr;

    if(maxProductoID >= 1)
    {
        ventasProducto = new long long[maxProductoID + 1];
        for(int i = 0; i <= maxProductoID; ++i) ventasProducto[i] = 0;
    }

    if(maxClienteID >= 1)
    {
        pedidosCliente = new int[maxClienteID + 1];
        recaudoCliente = new double[maxClienteID + 1];
        for(int i = 0; i <= maxClienteID; ++i)
        {
            pedidosCliente[i] = 0;
            recaudoCliente[i] = 0.0;
        }
    }


    rewind(p);
    while(fread(&reg, sizeof(DetallePedido), 1, p) == 1)
    {
        int idP = reg.getIdProducto();
        int idC = reg.getIdCliente();
        int cant = reg.getCantidad();
        double precio = reg.getPrecioUnitario();

        if(idP > 0 && idP <= maxProductoID)
        {
            ventasProducto[idP] += static_cast<long long>(cant);
        }
        if(idC > 0 && idC <= maxClienteID)
        {
            pedidosCliente[idC] += 1;
            recaudoCliente[idC] += static_cast<double>(cant) * precio;
        }
    }

    fclose(p);


    cout << "\n===== ESTADISTICAS =====\n";

    // Producto más vendido
    if(maxProductoID >= 1)
    {
        int idMasVendido = 0;
        long long maxV = ventasProducto[1];
        idMasVendido = 1;

        bool primer = true;
        for(int i = 1; i <= maxProductoID; ++i)
        {
            if(primer)
            {
                maxV = ventasProducto[i];
                idMasVendido = i;
                primer = false;
            }
            else
            {
                if(ventasProducto[i] > maxV)
                {
                    maxV = ventasProducto[i];
                    idMasVendido = i;
                }
            }
        }
        cout << "Producto mas vendido: ID " << idMasVendido
             << " | Cantidad: " << maxV << "\n";
    }
    else
    {
        cout << "No hay ventas por producto registradas.\n";
    }

    // Producto menos vendido
    if(maxProductoID >= 1)
    {
        int idMenosVendido = -1;
        long long minV = 0;
        bool encontradoConVentas = false;
        for(int i = 1; i <= maxProductoID; ++i)
        {
            if(ventasProducto[i] > 0)
            {
                if(!encontradoConVentas)
                {
                    minV = ventasProducto[i];
                    idMenosVendido = i;
                    encontradoConVentas = true;
                }
                else if(ventasProducto[i] < minV)
                {
                    minV = ventasProducto[i];
                    idMenosVendido = i;
                }
            }
        }
        if(encontradoConVentas)
        {
            cout << "Producto menos vendido: ID " << idMenosVendido
                 << " | Cantidad: " << minV << "\n";
        }
        else
        {
            cout << "No hay productos con ventas > 0\n";
        }
    }

    // Cliente mas frecuente (cant pedidos)
    if(maxClienteID >= 1)
    {
        int idClienteFrecuente = 1;
        int maxPedidos = pedidosCliente[1];
        bool primer = true;
        for(int i = 1; i <= maxClienteID; ++i)
        {
            if(primer)
            {
                maxPedidos = pedidosCliente[i];
                idClienteFrecuente = i;
                primer = false;
            }
            else
            {
                if(pedidosCliente[i] > maxPedidos)
                {
                    maxPedidos = pedidosCliente[i];
                    idClienteFrecuente = i;
                }
            }
        }
        cout << "Cliente mas frecuente: ID " << idClienteFrecuente
             << " | Pedidos: " << maxPedidos << "\n";
    }
    else
    {
        cout << "No hay datos de frecuencia de clientes.\n";
    }

    // Cliente que mas recaudo
    if(maxClienteID >= 1)
    {
        int idClienteRecaudo = 1;
        double maxRecaudo = recaudoCliente[1];
        bool primer2 = true;
        for(int i = 1; i <= maxClienteID; ++i)
        {
            if(primer2)
            {
                maxRecaudo = recaudoCliente[i];
                idClienteRecaudo = i;
                primer2 = false;
            }
            else
            {
                if(recaudoCliente[i] > maxRecaudo)
                {
                    maxRecaudo = recaudoCliente[i];
                    idClienteRecaudo = i;
                }
            }
        }
        cout << "Cliente con recaudacion: ID " << idClienteRecaudo
             << " | Monto: $" << maxRecaudo << "\n";
    }
    else
    {
        cout << "No hay datos de recaudacion de clientes.\n";
    }

    cout << "=========================\n";

    //Libera la memoria
    if(ventasProducto) delete[] ventasProducto;
    if(pedidosCliente) delete[] pedidosCliente;
    if(recaudoCliente) delete[] recaudoCliente;

    return true;
}
