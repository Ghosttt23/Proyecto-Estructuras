// ============================================================================
//  ReglaFeriado.cpp
//  Implementacion de ReglaFeriado.
// ============================================================================
#include "modelo/ReglaFeriado.h"
#include "modelo/Fecha.h"
#include "servicios/Validador.h"

ReglaFeriado::ReglaFeriado() {
    tipo = ' ';
    dia = 0;
    mes = 0;
    diasDesdePascua = 0;
    nombre = "";
}

ReglaFeriado::ReglaFeriado(char t, int d, int m, string nom) {
    tipo = t;
    dia = d;
    mes = m;
    diasDesdePascua = 0;
    nombre = nom;
}

ReglaFeriado::ReglaFeriado(int dias, string nom) {
    tipo = 'P';
    dia = 0;
    mes = 0;
    diasDesdePascua = dias;
    nombre = nom;
}

char ReglaFeriado::getTipo() const        { return tipo; }
int ReglaFeriado::getDia() const          { return dia; }
int ReglaFeriado::getMes() const          { return mes; }
int ReglaFeriado::getDiasDesdePascua() const { return diasDesdePascua; }
string ReglaFeriado::getNombre() const    { return nombre; }

// El 2000 fue bisiesto: asi el 29 de febrero tambien se acepta como fecha posible
bool ReglaFeriado::esValida() const {
    if (!Validador::esNombreFeriado(nombre)) return false;
    if (tipo == 'P') return diasDesdePascua >= -100 && diasDesdePascua <= 100;
    if (tipo != 'F' && tipo != 'T' && tipo != 'S') return false;
    return Fecha::esValida(dia, mes, 2000);
}
