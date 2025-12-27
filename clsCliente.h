#ifndef CLSCLIENTE_H_INCLUDED
#define CLSCLIENTE_H_INCLUDED
#include "clsFecha.h"
#include "clsDireccion.h"
class Cliente {
private:

    int idCliente;
    char nombre[30];
    char apellido[30];
    ///char direccion[50];
    char mail [40];
    char telefono[15];
    Fecha fechaNacimiento;
    Direccion domicilio;
    bool estado;

public:
    Cliente();
    Cliente(int id, const char *nomb, const char *ape, const char *correo,const char *tel, Fecha fnac, const Direccion &dom, bool est);

    void setIDcliente(int);
    void setNombre(const char *);
    void setApellido(const char *);
    void setMail(const char *);
    void setTelefono(const char *);
    void setFechaNacimiento(Fecha);
    void setDomicilio(const Direccion &d);
    void setEstado(bool);

    int getIDcliente();
    const char *getNombre();
    const char *getApellido();
    const char *getMail();
    const char *getTelefono();
    Fecha getFechaNacimiento();
    Direccion getDomicilio();
    bool getEstado();

    void Cargar();
    void Mostrar();
    int Leer();

    };

#endif // CLSCLIENTE_H_INCLUDED


