// ============================================================================
//  Asistencia.cpp
//  Implementacion de Asistencia: guarda entrada/salida y arma su clave unica.
// ============================================================================
#include "modelo/Asistencia.h"

Asistencia::Asistencia() {
    codigoProfesor = "";
    codigoNrc = "";
    fecha = "";
    franja = SIN_FRANJA;
    conEntrada = false;
    conSalida = false;
}

Asistencia::Asistencia(string codProf, string codNrc, string fec, Franja f) {
    codigoProfesor = codProf;
    codigoNrc = codNrc;
    fecha = fec;
    franja = f;
    conEntrada = false;
    conSalida = false;
}

string Asistencia::getCodigoProfesor() const { return codigoProfesor; }
string Asistencia::getCodigoNrc() const      { return codigoNrc; }
string Asistencia::getFecha() const          { return fecha; }
Franja Asistencia::getFranja() const         { return franja; }
Hora Asistencia::getEntrada() const          { return entrada; }
Hora Asistencia::getSalida() const           { return salida; }
bool Asistencia::tieneEntrada() const        { return conEntrada; }
bool Asistencia::tieneSalida() const         { return conSalida; }

void Asistencia::marcarEntrada(Hora h) {
    entrada = h;
    conEntrada = true;
}

void Asistencia::marcarSalida(Hora h) {
    salida = h;
    conSalida = true;
}

string Asistencia::generarClave(string codProf, string fec, string codNrc) {
    return codProf + "|" + fec + "|" + codNrc;
}

string Asistencia::clave() const {
    return generarClave(codigoProfesor, fecha, codigoNrc);
}

ostream& operator<<(ostream& os, const Asistencia& a) {
    os << a.fecha << " | NRC " << a.codigoNrc << " | Franja " << (int)a.franja << " | Entrada ";
    if (a.conEntrada) os << a.entrada; else os << "--:--";
    os << " | Salida ";
    if (a.conSalida) os << a.salida; else os << "--:--";
    return os;
}
