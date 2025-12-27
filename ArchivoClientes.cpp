#include <iostream>
#include "ArchivoClientes.h"

using namespace std;

///             INICIO CLASE CLIENTE ///
///             CARGAR CLIENTE       ///


 bool cargarRegistroCliente(Cliente reg){
FILE *pCliente;

pCliente=fopen("Clientes.dat","ab");
if(pCliente==nullptr) return false;

bool escrito=fwrite(&reg,sizeof(Cliente),1,pCliente);

fclose(pCliente);
return escrito;

}
///         MOSTRAR CLIENTE     ///
bool mostrarRegistroCliente(){

Cliente reg;
FILE *pCliente;

pCliente=fopen("Clientes.dat","rb");
if(pCliente==nullptr) return false;
    cout<<endl<<"-------------------------------------------"<<endl<<endl;
while(fread(&reg,sizeof(Cliente),1,pCliente)==1){
    if(reg.getEstado()== true){                                              ///no muestro los eliminados
    reg.Mostrar();
    cout<<endl<<"-------------------------------------------"<<endl<<endl;
        }
}

fclose(pCliente);
system("pause");
system("cls");
return true;
}

///MOSTRAR CLIENTE ELIMINADO ///
bool mostrarClienteEliminados(){
    Cliente reg;
    FILE *pCliente;

    bool hayEliminados = false;

    pCliente = fopen("Clientes.dat","rb");
    if (pCliente == nullptr)return false;
    while(fread(&reg,sizeof(Cliente),1,pCliente)==1){
        if(reg.getEstado()== false){                                            /// muestro los eliminados
            reg.Mostrar();
            cout<<endl<<"-------------------------------------------"<<endl<<endl;
             hayEliminados = true;
        }
    }

      if (!hayEliminados) {
        cout << "No hay clientes eliminados para mostrar." << endl;
    }

    fclose(pCliente);
    system("pause");
    system("cls");
    return true;
}

///  recuperar cliente eliminado  ///
bool recuperarClientePorID(int idBuscado) {
   FILE *p = fopen("Clientes.dat", "rb+");
    if (p == nullptr) {
        cout << "No se pudo abrir el archivo." << endl;
        return false;
    }

    Cliente reg;

    bool encontrado = false;      // si existe el ID

    while (fread(&reg, sizeof(Cliente), 1, p) == 1) {
        if (reg.getIDcliente() == idBuscado) {
            encontrado = true;

            if (reg.getEstado() == true) {
                cout << "El cliente existe pero NO esta eliminado. No se puede recuperar." << endl;
                fclose(p);
                return false;
            }
            reg.setEstado(true);

            fseek(p, -sizeof(Cliente), SEEK_CUR);
            fwrite(&reg, sizeof(Cliente), 1, p);

            cout << "Cliente con ID " << idBuscado
                 << " NOMBRE: " << reg.getNombre()
                 << " ha sido recuperado correctamente." << endl;

            fclose(p);

            return true;
        }
    }

    fclose(p);

    cout<<"EL CLIENTE CON ESE ID NO EXISTE "<<endl;
      system("pause");
    return false;
}

bool existenClientesEliminados() {
    FILE *p = fopen("Clientes.dat", "rb");
    if (p == nullptr) return false;

    Cliente reg;
    while (fread(&reg, sizeof(Cliente), 1, p) == 1) {
        if (reg.getEstado() == false) {   // si está eliminado
            fclose(p);
            return true;                 // encontramos uno → listo
        }
    }

    fclose(p);
    return false;   // no hay ninguno eliminado
}




int cantClientes()
{
    FILE *pCliente = fopen("Clientes.dat", "rb");
    if(pCliente == nullptr)
    {
        return 0;
    }
    fseek(pCliente, 0, SEEK_END);
    int cantidadRegistros = ftell(pCliente) / sizeof(Cliente);
    fclose(pCliente);
    return cantidadRegistros;
}

int cantClientesActivos() {
    FILE *pCliente = fopen("Clientes.dat", "rb");
    if (pCliente == nullptr) return 0;

    Cliente reg;
    int contador = 0;

    while (fread(&reg, sizeof(Cliente), 1, pCliente) == 1) {
        if (reg.getEstado() == true) {
            contador++;
        }
    }

    fclose(pCliente);
    return contador;
}

int getNewId() {                    ///para que no se repita el id, busco el ultimo y le sumo 1
    FILE *pCliente = fopen("Clientes.dat", "rb");
    if (pCliente == nullptr) return 1;

    Cliente reg;
    int maxID = 0;

    while (fread(&reg, sizeof(Cliente), 1, pCliente) == 1) {
        if (reg.getIDcliente() > maxID) {
            maxID = reg.getIDcliente();
        }
    }

    fclose(pCliente);
    return maxID + 1;
}

/*
 int getNewId(){   con este metodo cada tanto lo duplica
  return cantClientes()+1;
  }
*/

bool buscarPorId(int idBuscar) {
    Cliente aux;
    FILE *pCliente = fopen("Clientes.dat", "rb");
    if (pCliente == nullptr) return false;

    bool encontrado = false;

    while (fread(&aux, sizeof(Cliente), 1, pCliente) == 1) {

        if (aux.getIDcliente() == idBuscar) {
            encontrado = true;

            if (aux.getEstado() == false) {
                cout << "El cliente existe pero fue dado de baja." << endl;
            }
            else {
                cout << "\n--------------------------------------\n";
                aux.Mostrar();
                cout << "\n--------------------------------------\n";
            }

            fclose(pCliente);
            system("pause");
            return encontrado;
        }
    }

    fclose(pCliente);
    cout << "NO SE ENCONTRO UN CLIENTE CON ESE ID" << endl;
    system("pause");
    return false;
}
//
//bool buscarPorId(int idBuscar){                           CON ESTA FUNCION ME MUESTRA LOS ELIMINADOS
//    Cliente aux;
//   /// int id;
//    int cantidadRegistros=cantClientes();
//    bool estado=false;
//    cout<<"INGRESAR EL ID DEL CLIENTE A BUSCAR: ";
//    cin>>id;
//    FILE *pCliente= fopen("Clientes.dat","rb");
//    if(pCliente==nullptr)return false;
//    for(int i=0; i<cantidadRegistros; i++)
//    {
//        fread(&aux,sizeof(Cliente),1,pCliente);
//        if(id ==aux.getIDcliente())
//        {
//            cout<<endl<<"--------------------------------------"<<endl;
//            aux.Mostrar();
//            cout<<endl<<"--------------------------------------"<<endl;
//            estado=true;
//            fclose(pCliente);
//            return estado;
//        }
//    }
//    if(estado==false)
//    {
//        fclose(pCliente);
//        cout<<"NO SE ENCONTRÓ UN CLIENTE CON ESE ID"<<endl;
//        return estado;
//    }
//}

///BAJA LOGICA

bool eliminarClientePorID(int idBuscado) {
    FILE *p = fopen("Clientes.dat", "rb+");  // lectura + escritura
    if (p == nullptr) {
        cout << "No se pudo abrir el archivo." << endl;
        return false;
    }
    Cliente reg;
    bool encontrado = false;

    while (fread(&reg, sizeof(Cliente), 1, p) == 1) {
        if (reg.getIDcliente() == idBuscado) {
            encontrado = true;

            // Marco como eliminado (baja logica)
            reg.setEstado(false);

            // Volver un registro atrás en el archivo
            fseek(p, -sizeof(Cliente), SEEK_CUR);

            // Reescribir el registro modificado
            fwrite(&reg, sizeof(Cliente), 1, p);

            cout << "Cliente con ID " << idBuscado <<" nombre: "<<reg.getNombre() <<" Apellido: "<<reg.getApellido()<< " eliminado (baja logica)." << endl;
            break;
        }
    }

    fclose(p);

    if (!encontrado) {

        cout << "No se encontró ningún cliente con ese ID." << endl;

    }

    return encontrado;
}

// ==================================
//        ELIMINAR CLIENTE POR ID
// ==================================

//bool eliminarClientePorID(int idBuscado) {
//    FILE *original = fopen("Clientes.dat", "rb");
//    if (original == nullptr) {
//        cout << "No se pudo abrir el archivo original." << endl;
//        return false;
//    }
//
//    FILE *temporal = fopen("Temp.dat", "wb");
//    if (temporal == nullptr) {
//        cout << "No se pudo crear el archivo temporal." << endl;
//        fclose(original);
//        return false;
//    }
//
//    Cliente reg;
//    bool encontrado = false;
//
//    while (fread(&reg, sizeof(Cliente), 1, original)) {
//        if (reg.getIDcliente() == idBuscado) {
//            encontrado = true;
//            cout << "Cliente con ID " << idBuscado << " eliminado." << endl;
//
//        } else {
//            fwrite(&reg, sizeof(Cliente), 1, temporal);
//        }
//    }
//
//    fclose(original);
//    fclose(temporal);
//
//    remove("Clientes.dat");
//    rename("Temp.dat", "Clientes.dat");
//
//    if (!encontrado) {
//        cout << "No se encontró ningún cliente con ese ID." << endl;
//    }
//
//    return encontrado;
//}
