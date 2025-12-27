#include <iostream>
#include "clsCliente.h"
#include "clsDetallePedido.h"
#include "cargarCadena.h"
#include "clsProducto.h"
#include "clsPedido.h"
#include "verificaciones.h"

using namespace std;

void cargarCadena(char *palabra, int tam){
    int i=0;
    fflush(stdin);

    for( i=0; i<tam; i++)
    {
        palabra[i] = cin.get();

        if(palabra[i]== '\n')
        {
            break;
        }
    }
    palabra[i]= '\0';
    fflush(stdin);

}












