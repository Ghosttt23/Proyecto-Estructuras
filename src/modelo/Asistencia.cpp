// ============================================================================
//  Asistencia.cpp
//  Implementacion de Asistencia: guarda entrada/salida y arma su clave unica.
// ============================================================================
#include "modelo/Asistencia.h"

Asistencia::Asistencia() {
    cedula = "";
    fecha = "";
    bloque = 0;
    conEntrada = false;
    conSalida = false;
}

Asistencia::Asistencia(string ced, string fec, int bl) {
    cedula = ced;
    fecha = fec;
    bloque = bl;
    conEntrada = false;
    conSalida = false;
}

string Asistencia::getCedula() const { return cedula; }
string Asistencia::getFecha() const  { return fecha; }
int Asistencia::getBloque() const    { return bloque; }
Hora Asistencia::getEntrada() const  { return entrada; }
Hora Asistencia::getSalida() const   { return salida; }
bool Asistencia::tieneEntrada() const { return conEntrada; }
bool Asistencia::tieneSalida() const  { return conSalida; }

void Asistencia::marcarEntrada(Hora h) {
    entrada = h;
    conEntrada = true;
}

void Asistencia::marcarSalida(Hora h) {
    salida = h;
    conSalida = true;
}

string Asistencia::generarClave(string ced, string fec, int bl) {
    return ced + "|" + fec + "|" + to_string(bl);
}

string Asistencia::clave() const {
    return generarClave(cedula, fecha, bloque);
}

ostream& operator<<(ostream& os, const Asistencia& a) {
    os << a.fecha << " | Bloque " << a.bloque << " | Entrada ";
    if (a.conEntrada) os << a.entrada; else os << "--:--";
    os << " | Salida ";
    if (a.conSalida) os << a.salida; else os << "--:--";
    return os;
}
