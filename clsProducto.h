#ifndef CLSPRODUCTO_H_INCLUDED
#define CLSPRODUCTO_H_INCLUDED

class Producto{
private:
    int idProducto;
    char tipo[20];
    char variedad[100];
    float precio;
    bool activo;
    int stock;
    int stockTemp;

public:
    ///setters
    void setIdProducto(int);
    void setTipo( const char *); ///(1 a 3)
    void setVariedad(const char *);
    void setPrecio(float );
    void setActivo(bool );
    void setStock(int);

    ///getters

    int getIdProducto();
    const char *getTipo();
    const char *getVariedad();
    float getPrecio();
    bool getActivo();
    int getStock();

    void Cargar();
    void Mostrar();

};

bool ModificarStock(Producto reg);
bool mostrarStock();
bool verificarStock(int &cantidad,int &idProducto);
bool eliminarProducto(int idBuscado);
#endif // CLSPRODUCTO_H_INCLUDED
