#include <iostream>
#include "clsFecha.h"

using namespace std;

Fecha::Fecha() {
    dia = 1;
    mes = 1;
    anio = 1900;
}

Fecha::Fecha(int d, int m, int a) {
    dia = d;
    mes = m;
    anio = a;
}

/// SETTERS
void Fecha::setDia(int d) {
    dia = d;
}

void Fecha::setMes(int m) {
    mes = m;
}

void Fecha::setAnio(int a) {
    anio = a;
}

/// GETTERS
int Fecha::getDia() { return dia; }
int Fecha::getMes() { return mes; }
int Fecha::getAnio() { return anio; }

/// CARGAR (SIN VALIDACION)
void Fecha::cargar() {
    cout << "Dia: ";
    cin >> dia;

    cout << "Mes: ";
    cin >> mes;

    cout << "Anio: ";
    cin >> anio;
}

/// CARGAR FECHA CORRECTA (REPETIR HASTA QUE SEA VALIDA)
void Fecha::cargarFechaValida() {

    do {
        cout << "Dia: ";
        cin >> dia;

        cout << "Mes: ";
        cin >> mes;

        cout << "Anio: ";
        cin >> anio;

        if (!esCorrecta()) {
            cout << "Fecha invalida. Intente nuevamente.\n\n";
        }

    } while (!esCorrecta());
}

/// MOSTRAR
void Fecha::mostrar() {
    cout << dia << "/" << mes << "/" << anio;
}

/// VALIDACION COMPLETA
bool Fecha::esCorrecta() {
    if (anio < 1) return false;
    if (mes < 1 || mes > 12) return false;

    int diasMes;

    switch (mes) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            diasMes = 31;
            break;

        case 4: case 6: case 9: case 11:
            diasMes = 30;
            break;

        case 2:
            // Anio bisiesto
            if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))
                diasMes = 29;
            else
                diasMes = 28;
            break;
    }

    if (dia < 1 || dia > diasMes) return false;

    return true;
}
