#ifndef CLSDIRECCION_H_INCLUDED
#define CLSDIRECCION_H_INCLUDED

class Direccion{
private:
    char calle[30];
    char localidad[30];
public:
     Direccion();
    ///setters
    void setCalle(const char *);
    void setLocalidad(const char *);
    ///getters
    const char *getCalle();
    const char *getLocalidad();


    ///otros metodos
    void Cargar();
    void Mostrar();

};


#endif // CLSDIRECCION_H_INCLUDED
