#include <iostream>
#include <cstring>
#include "clsDireccion.h"
#include "cargarCadena.h"

using namespace std;

 Direccion::Direccion(){
     strcpy(calle,"");
     strcpy(localidad,"");
     }

 ///setters
void Direccion::setCalle(const char *street){

    strcpy(calle, street);
}

void Direccion::setLocalidad(const char *local){

    strcpy(localidad, local);
}

 ///getters
const char *Direccion::getCalle(){
    return calle;
}
const char *Direccion::getLocalidad(){

    return localidad;
}


 ///otros metodos
void Direccion::Cargar(){
    cout<<"Ingrese la calle: "<<endl;
    cargarCadena(calle, 29);
    cout<<"Ingrese la localidad: "<<endl;
    cargarCadena(localidad, 29);
}


void Direccion::Mostrar(){
    cout<<"Calle: "<<calle <<endl;
    cout<<"Localidad: "<<localidad<<endl;

}
