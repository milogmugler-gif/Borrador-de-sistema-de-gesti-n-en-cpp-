#include <iostream>
#include <cstring>
#include "clsProducto.h"
#include "cargarCadena.h"
#include "verificaciones.h"

using namespace std;

  ///setters
    void Producto::setIdProducto(int id){idProducto = id; }
    void Producto::setTipo( const char *tip){strcpy(tipo, tip); }
    void Producto::setVariedad(const char *sabor){strcpy(variedad, sabor);}
    void Producto::setPrecio(float cash){precio = cash; }
    void Producto::setActivo(bool a){activo = a;}
    void Producto::setStock(int cant){stock = cant;}

    ///getters
    int Producto::getIdProducto(){return idProducto;}
    const char *Producto::getTipo(){return tipo;}
    const char *Producto::getVariedad(){return variedad;}
    float Producto::getPrecio(){return precio;}
    bool Producto::getActivo(){return activo;}
    int Producto::getStock(){return stock;}

    ///otros metodos

////////////////////////////////////////////
///    carga producto verificando
///////////////////////////////////////////
   void Producto::Cargar() {
   int idAux = pedirNumero("INGRESE EL ID DEL NUEVO PRODUCTO: ");

    while (existeIDproducto(idAux)) {
        cout << "Ya existe un producto con ese ID. Ingrese otro.\n";
        idAux = pedirNumero("INGRESE EL ID DEL NUEVO PRODUCTO: ");
    }
    setIdProducto(idAux);

    cout << "SELECCIONE EL TIPO DE PRODUCTO: ";
    cargarCadena(tipo, 19);

    cout << "DESCRIPCION DEL PRODUCTO: ";
    cargarCadena(variedad, 99);

    cout << "PRECIO: $ ";
    cin >> precio;

    int stockAux = pedirNumero("INGRESE STOCK: ");
    setStock(stockAux);

    setActivo(true);
}


    void Producto::Mostrar(){
        cout<<"NUMERO DE ID: "<<idProducto <<endl;
        cout<<"TIPO DE PRODUCTO: "<<tipo <<endl;
        cout<<"DESCRIPCION DEL PRODUCTO: "<<variedad <<endl;
        cout<<"PRECIO: $"<<precio <<endl;
        cout<<"STOCK: "<<stock <<endl;

    }

                        ///        stock        ///

bool ModificarStock(Producto reg){

FILE *pStock;
pStock=fopen("Stock.dat","ab");
if(pStock==nullptr){
        cout<<"ALGO SALIO MAL"<<endl;
    return false;
}
bool escribo=fwrite(&reg,sizeof(Producto),1,pStock);
fclose(pStock);
return escribo;
}

            ///Mostrar   Stock ///

bool mostrarStock(){
    Producto reg;


FILE *pStock;
pStock=fopen("Stock.dat","rb");
if(pStock==nullptr)return false;
system("cls");
while(fread(&reg,sizeof(Producto),1,pStock)==1){
    cout<<endl;
    reg.Mostrar();
    cout<<"--------------------------"<<endl;
    cout<<endl;

}
        fclose(pStock);
        system("pause");
        system("cls");
}

                ///verificar stock///


bool verificarStock(int &cantidad, int &idProducto){
    FILE *pStock;
    Producto reg;

    pStock = fopen("Stock.dat", "rb+");
    if (pStock == nullptr) return false;

    while (fread(&reg, sizeof(Producto), 1, pStock) == 1) {
        if (idProducto == reg.getIdProducto()) {

            int nuevoStock = reg.getStock() - cantidad;
            reg.setStock(nuevoStock);
            if(reg.getStock()<0){
                cout<<"NO PUEDE HABER STOCK NEGATIVO PAPA..."<<endl;
                system( "pause");
                system("cls");
                return false;
            }

            fseek(pStock, -sizeof(Producto), SEEK_CUR);

            fwrite(&reg, sizeof(Producto), 1, pStock);

            cout << "Ahora quedan: " << nuevoStock<<" "<<idProducto << endl;

            fclose(pStock);
            return true;
        }
    }

    cout << "Producto no encontrado." << endl;
    fclose(pStock);
    return false;
}
            /// cambiar stock   ///


bool cambiarStock(){

    FILE *pStock;
    Producto reg;
    int idProducto, stock;

    pStock = fopen("Stock.dat", "rb+");
    if (pStock == nullptr) return false;

    cout << "INGRESE EL ID DEL PRODUCTO A MODIFICAR: ";
    cin >> idProducto;

    while (fread(&reg, sizeof(Producto), 1, pStock) == 1) {
        if (idProducto == reg.getIdProducto()) {
            cout << endl << "-----------" << endl;
            reg.Mostrar();
            cout << "-----------" << endl;

            cout << "INGRESAR LA CANTIDAD A AGREGAR AL STOCK: ";
            cin >> stock;


            int nuevoStock = reg.getStock() + stock;
            reg.setStock(nuevoStock);
            if((reg.getStock()+stock)<0){
                cout<<"NO PUEDE HABER STOCK NEGATIVO PAPA..."<<endl;
                system("pause");
                system("cls");
                return false;

            }


            fseek(pStock, -sizeof(Producto), SEEK_CUR);


            fwrite(&reg, sizeof(Producto), 1, pStock);

            cout << "Stock actualizado correctamente. Nuevo stock: " << nuevoStock << endl;

            fclose(pStock);
            return true;
        }
    }

    cout << "Producto no encontrado." << endl;
    fclose(pStock);
    return false;

}

bool eliminarProducto(int idBuscado){
    FILE *original=fopen("Stock.dat","rb");

      if (original == nullptr) {
        cout << "No se pudo abrir el archivo original." << endl;
        return false;
    }

    ///archivo temporal

    FILE *temporal = fopen("Temp.dat", "wb");
    if (temporal == nullptr) {
        cout << "No se pudo crear el archivo temporal." << endl;
        fclose(original);
        return false;
    }
    Producto reg;
bool encontrado = false;

    ///              Leer todos los registros

    while (fread(&reg, sizeof(Producto), 1, original)) {
        if (reg.getIdProducto() == idBuscado) {
            encontrado = true;
            cout << "Producto con ID " << idBuscado << " eliminado." << endl;


        }else{
         fwrite(&reg, sizeof(Producto), 1, temporal);
}

    }

    fclose(original);
    fclose(temporal);
    remove("Stock.dat");
    rename("Temp.dat", "Stock.dat");

    if (!encontrado) {
        cout << "No se encontró ningún producto con ese ID." << endl;
    }

return encontrado;
}
