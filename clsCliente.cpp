
#include <iostream>
#include <cstdio>
#include <cstring>
#include "clsCliente.h"
#include "clsDireccion.h"
#include "cargarCadena.h"
#include "clsFecha.h"
#include "verificaciones.h"
#include "ArchivoClientes.h"

using namespace std;
// ====================================
// IMPLEMENTACIÓN DE LOS CONSTRUCTORES
// ====================================

Cliente::Cliente() {
    idCliente = 0;
    strcpy(nombre, "");
    strcpy(apellido, "");
    strcpy(mail, "");
    strcpy(telefono, "");

    estado = true;     // o false
}
Cliente::Cliente(int id, const char *nomb, const char *ape, const char *correo, const char *tel, Fecha fnac,const Direccion &dom, bool est){
    setIDcliente(id);
    setNombre(nomb);
    setApellido(ape);
    setMail(correo);
    setTelefono(tel);
    setFechaNacimiento(fnac);
    setDomicilio(dom);
    setEstado(est);
}




// ====================================
// IMPLEMENTACIÓN DE LOS MÉTODOS CLIENTE
// ====================================

void Cliente::setIDcliente(int id){
    idCliente = id;
}

void Cliente::setNombre(const char *nom){
   strcpy(nombre, nom);
}

void Cliente::setApellido(const char *ape){
   strcpy(apellido, ape);
}
void Cliente::setMail(const char *email){
    strcpy(mail , email);
}

void Cliente::setTelefono(const char *tel){
     strcpy(telefono, tel);
}

void Cliente::setFechaNacimiento(Fecha fe){
    fechaNacimiento=fe;
}

void Cliente::setDomicilio(const Direccion &d) {
    domicilio = d;                               // copia el objeto completo
}
void Cliente::setEstado(bool est){
    estado = est;
}

Fecha Cliente::getFechaNacimiento(){return fechaNacimiento;}

const char *Cliente::getNombre(){return nombre;}
const char *Cliente::getApellido(){return apellido;}
int Cliente::getIDcliente(){return idCliente;}
const char *Cliente::getTelefono(){return telefono;}
const char *Cliente::getMail(){return mail; }
bool Cliente::getEstado(){return estado;}


// ====================================
//      CARGAR CLIENTE (VALIDADO)
// ====================================

void Cliente::Cargar(){
    idCliente = getNewId();

    cout << "Ingrese el nombre: " << endl;
    cargarCadena(nombre, 29);

    cout << "Ingrese el apellido: " << endl;
    cargarCadena(apellido, 29);

    int telAux = pedirNumero("Ingrese el telefono: ");
    sprintf(telefono, "%d", telAux);

    cout << "Ingrese el email: " << endl;
    cargarCadena(mail, 39);

    fechaNacimiento.cargarFechaValida();

    cout << "Ingrese el domicilio: " << endl;
    domicilio.Cargar();
}


// ================================
//     MOSTRAR CLIENTE
// ================================

void Cliente::Mostrar(){
    cout<<"Nombre: "<<nombre<<endl;
    cout<<"IdCliente: "<<idCliente<<endl;
    cout<<"Apellido: "<<apellido<<endl;
    cout<<"Telefono: "<<telefono<<endl;
    cout<<"Email: "<<mail<<endl;

    cout<<"FECHA DE NACIMIENTO"<<endl;
    fechaNacimiento.mostrar();

    cout<<endl<<"DOMICILIO"<<endl;
    domicilio.Mostrar();
}

//// ==================================
////        ELIMINAR CLIENTE POR ID
//// ==================================
//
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

