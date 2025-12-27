#ifndef CLSFECHA_H_INCLUDED
#define CLSFECHA_H_INCLUDED

class Fecha {
private:
    int dia;
    int mes;
    int anio;

public:
    /// Constructores
    Fecha();
    Fecha(int d, int m, int a);

    /// Setters
    void setDia(int d);
    void setMes(int m);
    void setAnio(int a);

    /// Getters
    int getDia();
    int getMes();
    int getAnio();

    /// Métodos
    void cargar();               // carga simple (sin validación)
    void cargarFechaValida();    // carga con validación automática
    void mostrar();
    bool esCorrecta();           // valida la fecha
};


#endif // CLSFECHA_H_INCLUDED
