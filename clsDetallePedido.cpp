#include <iostream>
#include "clsDetallePedido.h"
#include "clsCliente.h"
#include "clsPedido.h"
#include "clsProducto.h"
#include "verificaciones.h"
#include "cargarCadena.h"
#include "ArchivoPedido.h"
#include "Submenus.h"
using namespace std;

  // Setters
  DetallePedido::DetallePedido() {
    CantidadDiferenteProductos = 0;
    for(int i=0;i<30;i++){
        vecIdProductos[i] = 0;
        vecPrecioUnitario[i] = 0;
        vecCantProductos[i] = 0;
    }
}
    void DetallePedido::setIdDetalle(int id){idDetalle = id;}
    void DetallePedido::setIdPedido(int idp){idPedido = idp;}
    void DetallePedido::setIdProducto(int idProd){idProducto = idProd;}
    void DetallePedido::setIdCliente(int id) {idCliente = id;}
    void DetallePedido::setCantidad(int cant){cantidad = cant;}
    void DetallePedido::setPrecioUnitario(float precio){precioUnitario = precio;}
    void DetallePedido::setMetodoPago(int num){metodoPago = num;}
    void DetallePedido::setSubtotal(float subT){Subtotal=subT;}
    void DetallePedido::setCantidadDiferenteProductos(int cant_dif_prod){CantidadDiferenteProductos=cant_dif_prod;}


    // Getters

    int DetallePedido::getIdPedido(){return idPedido;}
    int DetallePedido::getIdProducto(){return idProducto;}
    int DetallePedido::getIdDetalle(){return idDetalle;}
    int DetallePedido::getIdCliente(){return idCliente;}
    int DetallePedido::getCantidad(){return cantidad;}
    float DetallePedido::getPrecioUnitario(){return precioUnitario;}
    int DetallePedido::getMetodoPago(){return metodoPago;}
    float DetallePedido::getSubtotal(){return Subtotal;}
    int DetallePedido::getCantidadDiferenteProductos(){return CantidadDiferenteProductos;}
    void DetallePedido::Cargar(){

    idDetalle = pedirNumero("ID Detalle: ");

    do {
        idCliente = pedirNumero("ID Cliente: ");
        if (!existeIDcliente(idCliente)) {
            cout << "Ese ID de cliente no existe. Intente nuevamente.\n";
        }
    } while (!existeIDcliente(idCliente));


    cout << "FECHA DEL PEDIDO:" << endl;
    fechaPedido.cargarFechaValida();


   // idPedido = pedirNumero("ID Pedido: ");
   ///id incrementál

    idPedido=getNewIdPedido();

    int can_dif_prod;
    cout<<"INGRESAR LA CANTIDAD DIFERENTES DE PRODUCTOS A COMPRAR:";
        cin>>can_dif_prod;

        CantidadDiferenteProductos=can_dif_prod;
    for(int i=0;i<can_dif_prod;i++){

    do {
        idProducto = pedirNumero("ID Producto: ");
        if (!existeIDproducto(idProducto)) {
            cout << "Ese ID de producto no existe. Intente nuevamente.\n";
        }
    } while (!existeIDproducto(idProducto));
           vecIdProductos[i]=idProducto;


    while (true) {
        cout << "Precio Unitario: $";
        if (cin >> precioUnitario) {
            if (precioUnitario >= 0.0f) break;
            cout << "El precio no puede ser negativo. Intente nuevamente.\n";
        } else {
            cout << "Entrada inválida. Ingrese un número para el precio.\n";
            cin.clear();
        cin.ignore(1000, '\n');
        }
    }
        vecPrecioUnitario[i]=precioUnitario;


    cantidad = pedirNumero("Cantidad: ");


    if (!verificarStock(cantidad, idProducto)) {
        cout << "No se pudo procesar el pedido por falta de stock o producto inexistente.\n";

    }

    vecCantProductos[i]=cantidad;

    cout<<endl<<"================================================"<<endl;
    }
}
/*
void DetallePedido::Cargar(){

    idDetalle = pedirNumero("ID Detalle: ");

    do {
        idCliente = pedirNumero("ID Cliente: ");
        if (!existeIDcliente(idCliente)) {
            cout << "Ese ID de cliente no existe. Intente nuevamente.\n";
        }
    } while (!existeIDcliente(idCliente));


    cout << "FECHA DEL PEDIDO:" << endl;
    fechaPedido.cargarFechaValida();


   // idPedido = pedirNumero("ID Pedido: ");
   ///id increment�l

    idPedido=getNewIdPedido();

    int can_dif_prod;
    cout<<"INGRESAR LA CANTIDAD DIFERENTES DE PRODUCTOS A COMPRAR:";
        cin>>can_dif_prod;

        CantidadDiferenteProductos=can_dif_prod;
    for(int i=0;i<can_dif_prod;i++){

    do {
        idProducto = pedirNumero("ID Producto: ");
        if (!existeIDproducto(idProducto)) {
            cout << "Ese ID de producto no existe. Intente nuevamente.\n";
        }
    } while (!existeIDproducto(idProducto));
           vecIdProductos[i]=idProducto;


   while (true) {
        Producto prod;
        DetallePedido obj;
  //          if(obtenerProductoPorId(idProducto, prod )){
            FILE *pProducto=fopen("Stock.dat","rb");
            for(int j=0;j<10;j++){
            fread(&prod,sizeof(Producto),1,pProducto);

             cout << "Precio Unitario: $" <<prod.getPrecio()<<endl;
            }
            fclose(pProducto);
             cout<<"ingrese el precio" <<endl;
             cin>> precioUnitario;



        if (precioUnitario) {
            if (precioUnitario >= 0.0f) break;
            cout << "El precio no puede ser negativo. Intente nuevamente.\n";
        } else {
            cout << "Entrada inv�lida. Ingrese un n�mero para el precio.\n";
            cin.clear();
        cin.ignore(1000, '\n');
        }
//    }else{
//        cout<<"el prod no existe!!!!!@@@@@@"<<endl;
//    }

    }
        vecPrecioUnitario[i]=precioUnitario;


    cantidad = pedirNumero("Cantidad: ");


    if (!verificarStock(cantidad, idProducto)) {
        cout << "No se pudo procesar el pedido por falta de stock o producto inexistente.\n";

    }

    vecCantProductos[i]=cantidad;

    cout<<endl<<"================================================"<<endl;
    }
}

int cantidadProductos(){
FILE *pProdcuto=fopen("Stock.dat","rb");

if(pProdcuto==nullptr){return 0};

fseek(pProdcuto,0,SEEK_END);
int cantProducos=ftell(pProdcuto) / sizeof(DetallePedido);
fclose(pProdcuto)
}
*/
  void DetallePedido::Mostrar() {
    //  DetallePedido obj;
    int totalDinero=0;
    cout<<"=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="<<endl;
    Cliente cliente;
    if(obtenerClientePorID(idCliente, cliente)){
        cout<<"Cliente #: "<<cliente.getIDcliente() <<" Nombre: "<<cliente.getNombre() <<endl;
    }else{
        cout << "Cliente: No encontrado" << endl;
    }
    cout<<"=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="<<endl;
    cout << "\nID Detalle: " << idDetalle << endl;
    cout << "ID Pedido: "  << idPedido  << endl;
    cout<<"=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="<<endl;
    cout<<"PRODUCTOS"<<endl;
    cout<<"------------------------------------------------------"<<endl;


    for(int i=0;i<CantidadDiferenteProductos;i++){
            Producto prod;
    if(obtenerProductoPorId(idProducto, prod)){
        cout <<"Producto: " <<prod.getTipo()  <<" |";
        cout <<"Cantidad: " << vecCantProductos[i] <<" |";
        cout <<" $" <<prod.getPrecio()       <<" |";

       }else{
       cout<<"PRODUCO NO ENCONTRADO******!"<<endl;
       }
    int subTotalAnterior;
    subTotalAnterior= vecCantProductos[i]*vecPrecioUnitario[i];
        totalDinero+=subTotalAnterior;
        cout<<"TOTAL: $"<<subTotalAnterior<<endl;
    }
    cout<<"------------------------------------------------------"<<endl;

    Subtotal = totalDinero;
    cout << "Subtotal: $" << Subtotal << endl;
    cout << "Fecha del pedido: ";
    fechaPedido.mostrar();

    cout<<endl<<"================================================"<<endl;
}
